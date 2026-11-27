
/*
  PROJECT: ECG Signal Transmission Using Pulse Code Modulation (PCM)

  HARDWARE:
  - ESP32 development board
  - LM324 ECG signal-conditioning circuit
  - ECG analogue output -> GPIO34
  - Battery-powered supply

  FUNCTIONALITY:
  1. ESP32 creates its own Wi-Fi access point.
  2. ESP32 reads the conditioned ECG signal through GPIO34.
  3. ADC readings are converted into 8-bit PCM codes.
  4. ESP32 hosts a web dashboard.
  5. Dashboard displays the ECG waveform and estimates pulse rate.

  IMPORTANT:
  - This is an educational prototype, not a medical device.
  - The ECG input must be safely conditioned and within the
    ESP32 ADC input voltage limits.
*/

#include <WiFi.h>
#include <WebServer.h>

// -------------------- HARDWARE CONFIGURATION --------------------

#define ECG_PIN 34

const char* WIFI_SSID = "ECG_PCM_Monitor";
const char* WIFI_PASSWORD = "ecgmonitor123";

WebServer server(80);

// -------------------- PCM CONFIGURATION --------------------

const int ADC_RESOLUTION_BITS = 12;
const int PCM_RESOLUTION_BITS = 8;

const int SAMPLE_RATE = 250;
const int BATCH_SIZE = 25;

const unsigned long SAMPLE_INTERVAL_US =
  1000000UL / SAMPLE_RATE;

// -------------------- DASHBOARD --------------------

const char dashboard[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">

  <title>ECG PCM Monitor</title>

  <style>
    * {
      box-sizing: border-box;
    }

    body {
      margin: 0;
      padding: 20px;
      background: #101820;
      color: #ffffff;
      font-family: Arial, sans-serif;
    }

    .container {
      max-width: 1000px;
      margin: auto;
    }

    h1 {
      text-align: center;
      color: #00e5a8;
    }

    .subtitle {
      text-align: center;
      color: #b7c4cc;
      margin-bottom: 25px;
    }

    .status {
      background: #1c2b35;
      padding: 14px;
      border-radius: 10px;
      margin-bottom: 18px;
      text-align: center;
    }

    .indicator {
      color: #00e5a8;
      font-weight: bold;
    }

    .cards {
      display: grid;
      grid-template-columns: repeat(auto-fit, minmax(180px, 1fr));
      gap: 15px;
      margin-bottom: 20px;
    }

    .card {
      background: #1c2b35;
      border-radius: 10px;
      padding: 20px;
      text-align: center;
    }

    .card h3 {
      color: #a9bac5;
      font-size: 14px;
      margin-top: 0;
    }

    .value {
      font-size: 30px;
      color: #00e5a8;
      font-weight: bold;
    }

    .chart-container {
      background: #1c2b35;
      padding: 15px;
      border-radius: 10px;
      margin-bottom: 20px;
    }

    .chart-container h2 {
      font-size: 18px;
      color: #00e5a8;
    }

    canvas {
      width: 100%;
      height: 300px;
      display: block;
      background: #071218;
      border-radius: 6px;
    }

    .info {
      background: #1c2b35;
      padding: 18px;
      border-radius: 10px;
      line-height: 1.8;
      color: #d4e0e6;
    }

    .warning {
      color: #ffc46b;
      font-size: 13px;
      margin-top: 15px;
      line-height: 1.5;
    }
  </style>
</head>

<body>

<div class="container">

  <h1>ECG PCM MONITOR</h1>

  <p class="subtitle">
    Real-Time ECG Signal Monitoring Using ESP32 and Wi-Fi
  </p>

  <div class="status">
    Connection Status:
    <span class="indicator" id="connection">Connecting...</span>
  </div>

  <div class="cards">

    <div class="card">
      <h3>Pulse Rate Estimate</h3>
      <div class="value" id="bpm">--</div>
      <p>BPM</p>
    </div>

    <div class="card">
      <h3>ADC Reading</h3>
      <div class="value" id="adc">--</div>
    </div>

    <div class="card">
      <h3>PCM Value</h3>
      <div class="value" id="pcm">--</div>
    </div>

    <div class="card">
      <h3>Sampling Frequency</h3>
      <div class="value" id="frequency">250</div>
      <p>Samples/second</p>
    </div>

  </div>

  <div class="chart-container">
    <h2>Live ECG Waveform</h2>
    <canvas id="ecgChart"></canvas>
  </div>

  <div class="info">

    <h3>System Information</h3>

    <div>Microcontroller: ESP32</div>
    <div>Analogue Input: GPIO34</div>
    <div>ADC Resolution: 12-bit nominal</div>
    <div>PCM Quantisation: 8-bit</div>
    <div>Sampling Rate: 250 Hz</div>
    <div>Communication: Wi-Fi Access Point</div>
    <div>Dashboard: Hosted directly by ESP32</div>

    <p class="warning">
      Pulse rate is an experimental estimate derived from the displayed
      signal. This prototype is not medically certified and must not
      be used for diagnosis or treatment.
    </p>

  </div>

</div>

<script>

const canvas = document.getElementById("ecgChart");
const ctx = canvas.getContext("2d");

const SAMPLE_RATE = 250;
const DISPLAY_SECONDS = 5;
const MAX_POINTS = SAMPLE_RATE * DISPLAY_SECONDS;

let waveform = [];
let previousSample = null;
let lastPeakTime = 0;
let peakTimes = [];
let pulseRate = "--";

function resizeCanvas() {
  const ratio = window.devicePixelRatio || 1;

  canvas.width = canvas.clientWidth * ratio;
  canvas.height = canvas.clientHeight * ratio;

  ctx.setTransform(ratio, 0, 0, ratio, 0, 0);

  drawWaveform();
}

window.addEventListener("resize", resizeCanvas);

function drawWaveform() {

  const width = canvas.clientWidth;
  const height = canvas.clientHeight;

  ctx.clearRect(0, 0, width, height);

  // Background grid

  ctx.strokeStyle = "#20333b";
  ctx.lineWidth = 1;

  for (let x = 0; x < width; x += width / 10) {
    ctx.beginPath();
    ctx.moveTo(x, 0);
    ctx.lineTo(x, height);
    ctx.stroke();
  }

  for (let y = 0; y < height; y += height / 8) {
    ctx.beginPath();
    ctx.moveTo(0, y);
    ctx.lineTo(width, y);
    ctx.stroke();
  }

  if (waveform.length < 2) return;

  const values = waveform.map(p => p.value);

  const minValue = Math.min(...values);
  const maxValue = Math.max(...values);
  const range = Math.max(maxValue - minValue, 1);

  const padding = 20;

  ctx.beginPath();
  ctx.strokeStyle = "#00e5a8";
  ctx.lineWidth = 2;

  waveform.forEach((point, index) => {

    const x = index / (MAX_POINTS - 1) * width;

    const y = height - padding -
      ((point.value - minValue) / range) *
      (height - padding * 2);

    if (index === 0) {
      ctx.moveTo(x, y);
    } else {
      ctx.lineTo(x, y);
    }

  });

  ctx.stroke();
}

// Basic experimental R-peak / pulse estimate.
// This is not a clinical ECG detection algorithm.

function analysePulse(sample, timestamp) {

  waveform.push({
    value: sample,
    time: timestamp
  });

  if (waveform.length > MAX_POINTS) {
    waveform.shift();
  }

  // Analyse the recent waveform range.

  if (waveform.length < SAMPLE_RATE * 2) {
    return;
  }

  const recent = waveform.slice(-SAMPLE_RATE * 2);

  const values = recent.map(p => p.value);

  const minimum = Math.min(...values);
  const maximum = Math.max(...values);

  const threshold = minimum + (maximum - minimum) * 0.75;

  // Detect a rising threshold crossing.

  if (
    previousSample !== null &&
    previousSample < threshold &&
    sample >= threshold
  ) {

    const timeSincePeak = timestamp - lastPeakTime;

    // Refractory period to reduce multiple detections.

    if (timeSincePeak > 300 && timeSincePeak < 2000) {

      lastPeakTime = timestamp;
      peakTimes.push(timestamp);

      peakTimes = peakTimes.filter(
        t => timestamp - t <= 10000
      );

      if (peakTimes.length >= 2) {

        const intervals = [];

        for (let i = 1; i < peakTimes.length; i++) {
          intervals.push(
            peakTimes[i] - peakTimes[i - 1]
          );
        }

        const averageInterval =
          intervals.reduce((a, b) => a + b, 0) /
          intervals.length;

        pulseRate = Math.round(60000 / averageInterval);

        if (pulseRate < 30 || pulseRate > 200) {
          pulseRate = "--";
        }

        document.getElementById("bpm").textContent = pulseRate;
      }
    }
  }

  previousSample = sample;
}

// Fetch PCM samples from the ESP32.

async function fetchECG() {

  try {

    const response = await fetch("/pcm");

    if (!response.ok) {
      throw new Error("HTTP error");
    }

    const data = await response.json();

    document.getElementById("connection").textContent = "Connected";

    document.getElementById("adc").textContent =
      data.adc[data.adc.length - 1];

    document.getElementById("pcm").textContent =
      data.samples[data.samples.length - 1];

    // Convert 8-bit PCM code back to a display value.
    // This is a code reconstruction for visualisation.

    const timestamp = Date.now();

    data.samples.forEach((code, index) => {

      const reconstructedValue = code;

      const sampleTime =
        timestamp -
        (data.samples.length - 1 - index) *
        (1000 / SAMPLE_RATE);

      analysePulse(reconstructedValue, sampleTime);

    });

    drawWaveform();

  } catch (error) {

    document.getElementById("connection").textContent =
      "Disconnected";

  }

}

// Request batches at approximately the sampling batch interval.

resizeCanvas();

setInterval(fetchECG, 120);

</script>

</body>
</html>
)rawliteral";

// -------------------- DASHBOARD ROUTE --------------------

void handleRoot() {
  server.send_P(200, "text/html", dashboard);
}

// -------------------- PCM DATA ROUTE --------------------

void handlePCM() {

  int adcSamples[BATCH_SIZE];
  int pcmSamples[BATCH_SIZE];

  unsigned long nextSampleTime = micros();

  // Acquire samples at the configured sampling interval.

  for (int i = 0; i < BATCH_SIZE; i++) {

    while ((long)(micros() - nextSampleTime) < 0) {
      // Wait for the next sampling instant.
    }

    adcSamples[i] = analogRead(ECG_PIN);

    // 12-bit nominal ADC value -> 8-bit PCM code.
    // Values 0-4095 map to 0-255.

    pcmSamples[i] = adcSamples[i] >> 4;

    nextSampleTime += SAMPLE_INTERVAL_US;
  }

  // Construct JSON response.

  String json;
  json.reserve(600);

  json = "{\"samples\":[";

  for (int i = 0; i < BATCH_SIZE; i++) {

    json += String(pcmSamples[i]);

    if (i < BATCH_SIZE - 1) {
      json += ",";
    }
  }

  json += "],\"adc\":[";

  for (int i = 0; i < BATCH_SIZE; i++) {

    json += String(adcSamples[i]);

    if (i < BATCH_SIZE - 1) {
      json += ",";
    }
  }

  json += "],\"sampling_rate\":250,\"pcm_bits\":8}";

  server.send(200, "application/json", json);
}

// -------------------- DEVICE INFORMATION ROUTE --------------------

void handleInfo() {

  String info = "{";
  info += "\"device\":\"ESP32\",";
  info += "\"adc_pin\":34,";
  info += "\"sampling_rate\":250,";
  info += "\"adc_bits\":12,";
  info += "\"pcm_bits\":8,";
  info += "\"batch_size\":25";
  info += "}";

  server.send(200, "application/json", info);
}

// -------------------- SETUP --------------------

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ECG PCM MONITOR");
  Serial.println("==============================");

  // Configure ADC.

  analogReadResolution(ADC_RESOLUTION_BITS);

  analogSetPinAttenuation(ECG_PIN, ADC_11db);

  pinMode(ECG_PIN, INPUT);

  // Start ESP32 Wi-Fi access point.

  WiFi.mode(WIFI_AP);

  bool accessPointStarted =
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);

  if (accessPointStarted) {

    Serial.println("Wi-Fi access point started.");

    Serial.print("SSID: ");
    Serial.println(WIFI_SSID);

    Serial.print("Password: ");
    Serial.println(WIFI_PASSWORD);

    Serial.print("Dashboard IP: ");
    Serial.println(WiFi.softAPIP());

  } else {

    Serial.println("Wi-Fi access point failed to start.");

  }

  // Configure web server routes.

  server.on("/", HTTP_GET, handleRoot);

  server.on("/pcm", HTTP_GET, handlePCM);

  server.on("/info", HTTP_GET, handleInfo);

  server.begin();

  Serial.println("Web server started.");
  Serial.println("Open http://192.168.4.1 in your browser.");
  Serial.println("==============================");
}

// -------------------- MAIN LOOP --------------------

void loop() {

  server.handleClient();

}
