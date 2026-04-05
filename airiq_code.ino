/*
 * AirIQ — FINAL VERSION (Blynk + Smart Fan Control)
 */
/* ── BLYNK CONFIG ───────────────────────── */

#define BLYNK_TEMPLATE_ID "TMPL3b9vlhRgt"
#define BLYNK_TEMPLATE_NAME "Air IQ"
#define BLYNK_AUTH_TOKEN "KZvboha2RzRc4xDfJRyMA-y83kN2jp9u"


#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <BlynkSimpleEsp32.h>



char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "AirIQ";
char pass[] = "12345678";

/* ── PINS ───────────────────────── */

#define DHTPIN      4
#define DHTTYPE     DHT22
#define MQ135_PIN   34
#define DSM_PIN     26
#define LD_RX       25
#define LD_TX       33
#define FAN_PIN     5   // ✅ FIXED

/* ── CONFIG ───────────────────────── */

const char* AP_SSID = "AirIQ";
const char* AP_PASS = "12345678";

/* MQ135 */
static const float RLOAD = 10.0f;
static const float MQ_RATIO_AIR = 3.6f;
static const float MQ_A = 116.6020682f;
static const float MQ_B = -2.769034857f;

/* DSM */
static const unsigned long DSM_WINDOW_MS = 30000UL;
static const float EMA_ALPHA = 0.2f;

/* Timing */
static const unsigned long WARMUP_MS = 180000UL;
static const unsigned long DHT_INTERVAL_MS = 3000UL;
static const unsigned long MQ_INTERVAL_MS  = 2000UL;
static const unsigned long LOG_INTERVAL_MS = 5000UL;

/* ── OBJECTS ───────────────────────── */

WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

/* ── SENSOR DATA ───────────────────────── */

struct SensorData {
  float temperature = NAN;
  float humidity    = NAN;
  float gas_ppm     = 0.0f;
  float dust_ugm3   = 0.0f;
  bool  occupancy   = true;
} sensors;

/* ── GLOBAL VARS ───────────────────────── */
// 🔥 MANUAL CONTROL GLOBAL
bool manualMode = false;
bool manualFanState = false;
unsigned long lastDHT = 0, lastMQ = 0, lastLog = 0, bootTime = 0;

float R0 = 0.0f;
bool r0Calibrated = false;
float r0Sum = 0.0f;
int r0Samples = 0;

unsigned long dsmWindowStart = 0;
unsigned long dsmLowPulse = 0;
float dsmEMA = 0.0f;
bool dsmFirstRead = true;
BLYNK_WRITE(V7) {
  int value = param.asInt();

  manualMode = true;
  manualFanState = value;

  digitalWrite(FAN_PIN, manualFanState ? HIGH : LOW);

  Serial.print("Manual Fan Control: ");
  Serial.println(manualFanState ? "ON" : "OFF");
}

/* FAN LOGIC */
unsigned long poorStartTime = 0;
bool fanState = false;

/* ── HELPERS ───────────────────────── */

float readMQ135_RS() {
  long total = 0;
  for (int i = 0; i < 5; i++) {
    total += analogRead(MQ135_PIN);
    delayMicroseconds(500);
  }
  float voltage = (total / 5.0f) * (3.3f / 4095.0f);
  voltage = max(voltage, 0.01f);
  return ((3.3f - voltage) / voltage) * RLOAD;
}

/* ── AIR SCORE ───────────────────────── */

int airScore() {
  int s = 100;
  if      (sensors.gas_ppm > 1000) s -= 30;
  else if (sensors.gas_ppm > 700)  s -= 15;
  if      (sensors.dust_ugm3 > 50) s -= 25;
  else if (sensors.dust_ugm3 > 25) s -= 10;
  if      (sensors.temperature > 30) s -= 10;
  if      (sensors.humidity > 70)    s -= 10;
  return max(s, 0);
}

/* ── SMART FAN CONTROL ───────────────────────── */

void controlFan() {

  // 🔥 Manual override
  if (manualMode) {
    digitalWrite(FAN_PIN, manualFanState ? HIGH : LOW);
    fanState = manualFanState;
    return;
  }

  int score = airScore();

  if (score <= 50) {
    if (poorStartTime == 0) {
      poorStartTime = millis();
    }

    if (millis() - poorStartTime > 5000) {
      digitalWrite(FAN_PIN, HIGH);
      fanState = true;
    }

  } else if (score >= 60) {
    poorStartTime = 0;
    digitalWrite(FAN_PIN, LOW);
    fanState = false;
  }
}

/* ── BLYNK SEND ───────────────────────── */

void sendToBlynk() {
  Blynk.virtualWrite(V0, sensors.temperature);
  Blynk.virtualWrite(V1, sensors.humidity);
  Blynk.virtualWrite(V2, sensors.gas_ppm);
  Blynk.virtualWrite(V3, sensors.dust_ugm3);
  Blynk.virtualWrite(V4, airScore());
  Blynk.virtualWrite(V5, fanState);
  Blynk.virtualWrite(V6, sensors.occupancy ? 1 : 0);
}

/* ── WEB HANDLERS ───────────────────────── */

void handleData() {
  char buf[200];
  snprintf(buf, sizeof(buf),
    "{\"temperature\":%.1f,\"humidity\":%.1f,\"gas\":%.0f,\"dust\":%.1f,\"air\":%d}",
    sensors.temperature,
    sensors.humidity,
    sensors.gas_ppm,
    sensors.dust_ugm3,
    airScore()
  );
  server.send(200, "application/json", buf);
}

/* ── SETUP ───────────────────────── */

void setup() {
  Serial.begin(115200);
  bool manualMode = false;
bool manualFanState = false;

  dht.begin();
  pinMode(DSM_PIN, INPUT);

  pinMode(FAN_PIN, OUTPUT);
  digitalWrite(FAN_PIN, LOW);

  Serial2.begin(256000, SERIAL_8N1, LD_RX, LD_TX);

  /* WiFi */
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");

  /* Blynk */
  Blynk.begin(auth, ssid, pass);

  /* Local server */
  server.on("/data", handleData);
  server.begin();

  bootTime = millis();
  dsmWindowStart = millis();
}

/* ── LOOP ───────────────────────── */

void loop() {

  Blynk.run();
  server.handleClient();

  unsigned long now = millis();

  /* DHT */
  if (now - lastDHT >= DHT_INTERVAL_MS) {
    lastDHT = now;
    sensors.temperature = dht.readTemperature();
    sensors.humidity    = dht.readHumidity();
  }

  /* MQ135 */
  if (now - lastMQ >= MQ_INTERVAL_MS) {
    lastMQ = now;
    float rs = readMQ135_RS();

    if (!r0Calibrated) {
      r0Sum += rs;
      r0Samples++;

      if ((now - bootTime) >= WARMUP_MS && r0Samples > 0) {
        R0 = (r0Sum / r0Samples) / MQ_RATIO_AIR;
        r0Calibrated = true;
      }

      float fallbackR0 = 76.63f;
      sensors.gas_ppm = MQ_A * powf(rs / fallbackR0, MQ_B);

    } else {
      sensors.gas_ppm = MQ_A * powf(rs / R0, MQ_B);
    }
  }

  /* DSM */
  unsigned long dur = pulseIn(DSM_PIN, LOW, 10000UL);
  if (dur > 0) dsmLowPulse += dur;

  if (now - dsmWindowStart >= DSM_WINDOW_MS) {
    float ratio = (float)dsmLowPulse / (DSM_WINDOW_MS * 1000.0f);
    float conc = 1.1 * pow(ratio*100,3) - 3.8 * pow(ratio*100,2) + 520 * ratio*100 + 0.62;

    dsmEMA = dsmFirstRead ? conc : (EMA_ALPHA * conc + (1-EMA_ALPHA)*dsmEMA);
    dsmFirstRead = false;

    sensors.dust_ugm3 = constrain(dsmEMA * 0.0026f, 0, 500);

    dsmLowPulse = 0;
    dsmWindowStart = now;
  }

  /* Occupancy */
  sensors.occupancy = true;
  while (Serial2.available()) Serial2.read();

  /* FAN CONTROL */
  controlFan();

  /* SEND TO BLYNK */
  static unsigned long lastBlynk = 0;
  if (now - lastBlynk > 2000) {
    lastBlynk = now;
    sendToBlynk();
  }

  /* LOG */
  if (now - lastLog >= 2000) {
  lastLog = now;

  Serial.println("------ SENSOR DATA ------");

  Serial.print("Temperature: ");
  Serial.print(sensors.temperature);
  Serial.println(" °C");

  Serial.print("Humidity: ");
  Serial.print(sensors.humidity);
  Serial.println(" %");

  Serial.print("Gas (PPM): ");
  Serial.print(sensors.gas_ppm);
  Serial.println(" ppm");

  Serial.print("Dust (PM2.5): ");
  Serial.print(sensors.dust_ugm3);
  Serial.println(" ug/m3");

  Serial.print("Air Score: ");
  Serial.println(airScore());

  Serial.print("Occupancy: ");
  Serial.println(sensors.occupancy ? "Detected" : "None");

  Serial.print("Fan State: ");
  Serial.println(fanState ? "ON" : "OFF");

  Serial.println("--------------------------\n");
}
}
