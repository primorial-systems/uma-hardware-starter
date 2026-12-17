/*
 * ============================================================================
 * PRIMORIAL SYSTEMS — Day-1 5x5 Weekend Computational Surface Starter (ESP32)
 * Repository: https://github.com/primorial-systems/uma-hardware-starter
 * Companion Python SDK: https://github.com/primorial-systems/surfaceos
 *
 * Build a real 25-node physical elliptic admittance computer in one evening:
 *   - 3D-print `3d_print_stl/UMA_Day1_5x5_Weekend_Surface_P2S.stl`
 *   - Populate 40x 1.0 kOhm through-hole resistors across nearest-neighbor bonds
 *   - Wire 12 perimeter ports (E01..E12) + 9 interior ADC taps to a standard
 *     ESP32-WROOM-32 DevKitC over USB-Serial (115200 baud, newline JSON)
 * ============================================================================
 */

#include <Arduino.h>
#include <WiFi.h>

static const int P5_PORT_PINS[12] = {
  4, 16, 17,   // E01..E03 (North)
  18, 19, 21,  // E04..E06 (East)
  22, 23, 25,  // E07..E09 (South)
  26, 13, 14   // E10..E12 (West)
};

static const int P5_INT_ADC_PINS[9] = {
  36, 39, 34,  // Row 1: (1,1), (1,2), (1,3)
  35, 32, 33,  // Row 2: (2,1), (2,2), (2,3)
  27, 12, 15   // Row 3: (3,1), (3,2), (3,3)
};

static float g_basePhi5[11][9];
static float g_baseEnergy5[9];
static bool  g_calibrated5 = false;

float readNodeVolts(int pin, int samples = 16) {
  uint32_t acc = 0;
  for (int s = 0; s < samples; s++) {
    acc += analogReadMilliVolts(pin);
  }
  return (acc / (float)samples) * 0.001f;
}

void setAll5x5PortsHighZ() {
  for (int p = 0; p < 12; p++) {
    pinMode(P5_PORT_PINS[p], INPUT);
  }
}

void apply5x5BoundaryPattern(int k) {
  for (int p = 0; p < 12; p++) {
    float th = 2.0f * PI * ((k / 2 + 1) * p) / 12.0f;
    float base = (k % 2 == 0) ? cosf(th) : sinf(th);
    if (base > 0.32f) {
      pinMode(P5_PORT_PINS[p], OUTPUT);
      digitalWrite(P5_PORT_PINS[p], HIGH);
    } else if (base < -0.32f) {
      pinMode(P5_PORT_PINS[p], OUTPUT);
      digitalWrite(P5_PORT_PINS[p], LOW);
    } else {
      pinMode(P5_PORT_PINS[p], INPUT);
    }
  }
  delayMicroseconds(350);
}

int kModeOffset(int modeK) {
  return (modeK / 2) + 1;
}

void compute5x5LocalEnergies(const float phi[9], int modeK, float outG[9]) {
  float perimV[12];
  for (int p = 0; p < 12; p++) {
    float th = 2.0f * PI * (kModeOffset(modeK) * p) / 12.0f;
    float base = (modeK % 2 == 0) ? cosf(th) : sinf(th);
    perimV[p] = (base > 0.32f) ? 3.30f : ((base < -0.32f) ? 0.00f : 1.65f);
  }
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 3; c++) {
      int idx = r * 3 + c;
      float vm = phi[idx];
      float vN = (r == 0) ? perimV[c]     : phi[(r - 1) * 3 + c];
      float vS = (r == 2) ? perimV[8 - c] : phi[(r + 1) * 3 + c];
      float vE = (c == 2) ? perimV[3 + r] : phi[r * 3 + (c + 1)];
      float vW = (c == 0) ? perimV[11 - r]: phi[r * 3 + (c - 1)];
      float dN = vm - vN, dS = vm - vS, dE = vm - vE, dW = vm - vW;
      outG[idx] = 0.5f * (dN * dN + dS * dS + dE * dE + dW * dW);
    }
  }
}

void calibrate5x5Baseline() {
  for (int m = 0; m < 9; m++) g_baseEnergy5[m] = 0.0f;
  for (int k = 0; k < 11; k++) {
    apply5x5BoundaryPattern(k);
    float G[9];
    for (int m = 0; m < 9; m++) {
      g_basePhi5[k][m] = readNodeVolts(P5_INT_ADC_PINS[m], 24);
    }
    compute5x5LocalEnergies(g_basePhi5[k], k, G);
    for (int m = 0; m < 9; m++) g_baseEnergy5[m] += G[m];
  }
  setAll5x5PortsHighZ();
  g_calibrated5 = true;
}

void run5x5ScanAndStreamJSON() {
  if (!g_calibrated5) calibrate5x5Baseline();
  float liveEnergy[9] = {0};
  float bornMap[9]    = {0};
  float snapPhi[9]    = {0};

  for (int k = 0; k < 11; k++) {
    apply5x5BoundaryPattern(k);
    float phi[9], G_live[9];
    for (int m = 0; m < 9; m++) {
      phi[m] = readNodeVolts(P5_INT_ADC_PINS[m], 12);
      if (k == 0) snapPhi[m] = phi[m];
    }
    compute5x5LocalEnergies(phi, k, G_live);
    for (int m = 0; m < 9; m++) {
      liveEnergy[m] += G_live[m];
      float d = phi[m] - g_basePhi5[k][m];
      bornMap[m] += d * d;
    }
  }
  setAll5x5PortsHighZ();

  Serial.print("{\"mode\":\"DAY1_5X5\",\"grid\":3,\"phi\":[");
  for (int m = 0; m < 9; m++) {
    Serial.print(snapPhi[m], 3);
    if (m < 8) Serial.print(",");
  }
  Serial.print("],\"born\":[");
  for (int m = 0; m < 9; m++) {
    Serial.print(bornMap[m], 4);
    if (m < 8) Serial.print(",");
  }
  Serial.print("],\"ratio\":[");
  for (int m = 0; m < 9; m++) {
    float ratio = (g_baseEnergy5[m] > 1e-4f) ? (g_baseEnergy5[m] / fmaxf(liveEnergy[m], 0.03f)) : 1.0f;
    Serial.print(ratio, 3);
    if (m < 8) Serial.print(",");
  }
  Serial.println("]}");
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_OFF);
  btStop();
  analogReadResolution(12);
  setAll5x5PortsHighZ();
  delay(300);
  Serial.println("{\"status\":\"PRIMORIAL_DAY1_5X5_STARTER_READY\",\"fw\":\"1.0.0\"}");
}

void loop() {
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "CAL") {
      calibrate5x5Baseline();
      Serial.println("{\"event\":\"CALIBRATED_BASELINE\"}");
    }
  }
  run5x5ScanAndStreamJSON();
  delay(100);
}
