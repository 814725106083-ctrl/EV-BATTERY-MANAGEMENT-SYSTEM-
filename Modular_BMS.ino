#include <Arduino.h>

// =====================================
// TASK 1: MODULAR BATTERY MANAGEMENT
// =====================================

#define CELL_COUNT 4

#if CELL_COUNT < 4 || CELL_COUNT > 16
#error "CELL_COUNT must be between 4 and 16"
#endif

// Battery operating conditions
float stateOfCharge = 75.0;
float dischargeRate = 1.5;

// Cell voltage readings
float cellVoltage[CELL_COUNT] = {3.92, 3.90, 3.95, 3.91};

// Previous readings
float previousVoltage[CELL_COUNT];

// Battery information structure
struct BatteryData {
  float highestVoltage;
  float lowestVoltage;
  float imbalance;
  float previousImbalance;
  float imbalanceTrend;
  float adaptiveThreshold;

  int strongestCell;
  int weakestCell;

  bool increasing;
  bool decreasing;
  bool initialized;
};

BatteryData battery;
unsigned long lastTrendCheck = 0;
const unsigned long TREND_INTERVAL = 5000;

// =====================================
// INITIALIZATION
// =====================================

void initializeBMS() {
  battery.highestVoltage = 0;
  battery.lowestVoltage = 0;
  battery.imbalance = 0;
  battery.previousImbalance = 0;
  battery.imbalanceTrend = 0;

  battery.strongestCell = 0;
  battery.weakestCell = 0;

  battery.increasing = false;
  battery.decreasing = false;
  battery.initialized = false;

  for (int i = 0; i < CELL_COUNT; i++) {
    previousVoltage[i] = cellVoltage[i];
  }
}

// =====================================
// ADAPTIVE THRESHOLD
// =====================================

float calculateThreshold(float soc, float rate) {
  return 0.03 +
         (100.0 - soc) * 0.0002 +
         rate * 0.002;
}

// =====================================
// BATTERY ANALYSIS ENGINE
// =====================================

void analyzeBattery() {

  battery.highestVoltage = cellVoltage[0];
  battery.lowestVoltage = cellVoltage[0];

  battery.strongestCell = 0;
  battery.weakestCell = 0;

  for (int i = 1; i < CELL_COUNT; i++) {

    if (cellVoltage[i] > battery.highestVoltage) {
      battery.highestVoltage = cellVoltage[i];
      battery.strongestCell = i;
    }

    if (cellVoltage[i] < battery.lowestVoltage) {
      battery.lowestVoltage = cellVoltage[i];
      battery.weakestCell = i;
    }
  }

  // Calculate voltage imbalance
  battery.imbalance =
      battery.highestVoltage - battery.lowestVoltage;
//Calculate adaptive threshold
  battery.adaptiveThreshold =
      calculateThreshold(stateOfCharge, dischargeRate);

  // Calculate imbalance trend
  if (battery.initialized) {
    Serial.println("-----TREND DEBUG-----");
    battery.imbalanceTrend =
        battery.imbalance - battery.previousImbalance;
        
    Serial.print("Previous Imbalance: ");
    Serial.println(battery.previousImbalance, 4);

    Serial.print("Current Imbalance: ");
    Serial.println(battery.imbalance, 4);

    Serial.print("Trend Difference: ");
    Serial.println(battery.imbalanceTrend, 4);

    battery.increasing =
        battery.imbalanceTrend > 0.0001;

    battery.decreasing =
        battery.imbalanceTrend < -0.0001;
  }
  else {
    battery.increasing = false;
    battery.decreasing = false;
    battery.imbalanceTrend = 0;
  }

  // Save current imbalance for next comparison
 
  battery.initialized = true;

  // Save current voltage readings
  for (int i = 0; i < CELL_COUNT; i++) {
    previousVoltage[i] = cellVoltage[i];
  }
}

// =====================================
// DISPLAY BATTERY INFORMATION
// =====================================

void displayBatteryData() {

  Serial.println("\n===== BATTERY MANAGEMENT SYSTEM =====");

  Serial.print("Number of Cells: ");
  Serial.println(CELL_COUNT);

  for (int i = 0; i < CELL_COUNT; i++) {
    Serial.print("Cell ");
    Serial.print(i + 1);
    Serial.print(" Voltage: ");
    Serial.print(cellVoltage[i], 3);
    Serial.println(" V");
  }

  Serial.print("Strongest Cell: ");
  Serial.println(battery.strongestCell + 1);

  Serial.print("Highest Voltage: ");
  Serial.println(battery.highestVoltage, 3);

  Serial.print("Weakest Cell: ");
  Serial.println(battery.weakestCell + 1);

  Serial.print("Lowest Voltage: ");
  Serial.println(battery.lowestVoltage, 3);

  Serial.print("Voltage Imbalance: ");
  Serial.print(battery.imbalance, 3);
  Serial.println(" V");

  Serial.print("Adaptive Threshold: ");
  Serial.print(battery.adaptiveThreshold, 3);
  Serial.println(" V");

  Serial.print("SoC: ");
  Serial.print(stateOfCharge);
  Serial.println(" %");

  Serial.print("Discharge Rate: ");
  Serial.println(dischargeRate);

  if (battery.increasing) {
    Serial.println("Imbalance Trend: INCREASING");
  }
  else if (battery.decreasing) {
    Serial.println("Imbalance Trend: DECREASING");
  }
  else {
    Serial.println("Imbalance Trend: STABLE");
  }

  if (battery.imbalance > battery.adaptiveThreshold) {
    Serial.println("WARNING: VOLTAGE IMBALANCE HIGH!");
  }
  else {
    Serial.println("Battery Status: NORMAL");
  }

  Serial.println("=====================================");
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  pinMode(34, INPUT);
  pinMode(35, INPUT);
  pinMode(32, INPUT);
  pinMode(33, INPUT);

  initializeBMS();

  Serial.println("Modular BMS Engine Started");
}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  // Read four potentiometers
  int adc1 = analogRead(34);
  int adc2 = analogRead(35);
  int adc3 = analogRead(32);
  int adc4 = analogRead(33);

  // Convert ADC readings into simulated cell voltages
  cellVoltage[0] = 3.0 + (adc1 / 4095.0) * 1.2;
  cellVoltage[1] = 3.0 + (adc2 / 4095.0) * 1.2;
  cellVoltage[2] = 3.0 + (adc3 / 4095.0) * 1.2;
  cellVoltage[3] = 3.0 + (adc4 / 4095.0) * 1.2;
  // Update SoC
stateOfCharge -= 0.1;

if (stateOfCharge < 20.0) {
  stateOfCharge = 100.0;
}

// Update discharge rate
dischargeRate = random(10, 40) / 10.0;

  // Display ADC readings
  Serial.print("Cell 1 ADC: ");
  Serial.println(adc1);

  Serial.print("Cell 2 ADC: ");
  Serial.println(adc2);

  Serial.print("Cell 3 ADC: ");
  Serial.println(adc3);

  Serial.print("Cell 4 ADC: ");
  Serial.println(adc4);

  // Analyze and display battery data
  analyzeBattery();
  displayBatteryData();

  delay(2000);
}