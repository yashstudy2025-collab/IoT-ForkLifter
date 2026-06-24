/*
 * =====================================================
 *   IoT-Based Fork Lifter Robot — ESP8266 + Blynk
 * =====================================================
 *
 * Hardware:
 *   - ESP8266 (NodeMCU / Wemos D1 Mini)
 *   - L298N Dual Motor Driver
 *   - 4x Vega DC Motors (paired: Left pair + Right pair)
 *   - 1x Vega DC Motor (Fork Lift mechanism)
 *   - 4-Channel Relay Module (controls fork motor direction)
 *   - 3S Li-ion Battery Pack (~12V)
 *   - Buck Converter (12V → 5V for ESP8266)
 *
 * Drive Logic:
 *   - Motor Pair A (Left  side) → L298N Channel A (IN1, IN2, ENA)
 *   - Motor Pair B (Right side) → L298N Channel B (IN3, IN4, ENB)
 *   - Forward  : Both sides clockwise
 *   - Backward : Both sides counter-clockwise
 *   - Turn Right: Left CW  + Right CCW (pivot turn)
 *   - Turn Left : Left CCW + Right CW  (pivot turn)
 *
 * Fork Motor via Relay:
 *   - RELAY1 (FORK_UP)  : energises relay to drive fork motor UP
 *   - RELAY2 (FORK_DOWN): energises relay to drive fork motor DOWN
 *   (Relay module is ACTIVE LOW — HIGH = relay OFF)
 *
 * Blynk Virtual Pins:
 *   V0 — Forward  (Button widget, SWITCH or PUSH mode)
 *   V1 — Backward
 *   V2 — Turn Left
 *   V3 — Turn Right
 *   V4 — Fork Up   (Button widget, PUSH mode recommended)
 *   V5 — Fork Down
 *
 * Setup:
 *   1. Install libraries: Blynk (2.x), ESP8266WiFi
 *   2. Create a Blynk IoT template and get Auth Token
 *   3. Fill in BLYNK_TEMPLATE_ID, BLYNK_AUTH_TOKEN, ssid, pass below
 *   4. Upload and open Blynk app → add button widgets on V0–V5
 *
 * Author : [Your Name]
 * Date   : 2026
 * =====================================================
 */

// ── Blynk credentials (fill before uploading) ─────────────────────────────
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "IoT Fork Lifter"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

// ── Libraries ─────────────────────────────────────────────────────────────
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// ── WiFi credentials ──────────────────────────────────────────────────────
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ── L298N Pin Mapping (NodeMCU GPIO labels) ───────────────────────────────
//    Left  motor pair → L298N Channel A
#define ENA   D1    // PWM — Left  motor speed
#define IN1   D2    // Left  motor direction pin 1
#define IN2   D3    // Left  motor direction pin 2

//    Right motor pair → L298N Channel B
#define ENB   D4    // PWM — Right motor speed
#define IN3   D5    // Right motor direction pin 1
#define IN4   D6    // Right motor direction pin 2

// ── 4-Channel Relay Pin Mapping ───────────────────────────────────────────
//    Most relay modules are ACTIVE LOW (LOW = relay ON, HIGH = relay OFF)
#define RELAY_FORK_UP    D7   // Relay CH1 — Fork motor UP direction
#define RELAY_FORK_DOWN  D8   // Relay CH2 — Fork motor DOWN direction
// CH3 & CH4 reserved for future expansion (e.g., horn, lights)
// #define RELAY_CH3     D9
// #define RELAY_CH4     D10

// ── Motor Speed (0–1023 on ESP8266 analogWrite) ───────────────────────────
#define DRIVE_SPEED  800    // ~78% duty cycle; tune as needed

// ── State flags (set by Blynk callbacks) ──────────────────────────────────
bool fwd  = false;
bool bwd  = false;
bool lft  = false;
bool rgt  = false;

// ═══════════════════════════════════════════════════════════════════════════
//  MOTOR HELPER FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════════

void stopDrive() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void driveForward() {
  analogWrite(ENA, DRIVE_SPEED);
  analogWrite(ENB, DRIVE_SPEED);
  digitalWrite(IN1, HIGH);  // Left  CW
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);  // Right CW
  digitalWrite(IN4, LOW);
}

void driveBackward() {
  analogWrite(ENA, DRIVE_SPEED);
  analogWrite(ENB, DRIVE_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);  // Left  CCW
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);  // Right CCW
}

void pivotRight() {
  // Left side forward, Right side backward → spins right
  analogWrite(ENA, DRIVE_SPEED);
  analogWrite(ENB, DRIVE_SPEED);
  digitalWrite(IN1, HIGH);  // Left  CW
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);  // Right CCW
}

void pivotLeft() {
  // Left side backward, Right side forward → spins left
  analogWrite(ENA, DRIVE_SPEED);
  analogWrite(ENB, DRIVE_SPEED);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);  // Left  CCW
  digitalWrite(IN3, HIGH);  // Right CW
  digitalWrite(IN4, LOW);
}

// Evaluate state flags and drive accordingly
void updateDrive() {
  if      (fwd) driveForward();
  else if (bwd) driveBackward();
  else if (rgt) pivotRight();
  else if (lft) pivotLeft();
  else          stopDrive();
}

// ═══════════════════════════════════════════════════════════════════════════
//  BLYNK VIRTUAL PIN HANDLERS
// ═══════════════════════════════════════════════════════════════════════════

BLYNK_WRITE(V0) {          // Forward button
  fwd = param.asInt();
  if (fwd) { bwd = false; lft = false; rgt = false; }
  updateDrive();
}

BLYNK_WRITE(V1) {          // Backward button
  bwd = param.asInt();
  if (bwd) { fwd = false; lft = false; rgt = false; }
  updateDrive();
}

BLYNK_WRITE(V2) {          // Turn Left button
  lft = param.asInt();
  if (lft) { fwd = false; bwd = false; rgt = false; }
  updateDrive();
}

BLYNK_WRITE(V3) {          // Turn Right button
  rgt = param.asInt();
  if (rgt) { fwd = false; bwd = false; lft = false; }
  updateDrive();
}

BLYNK_WRITE(V4) {          // Fork UP (PUSH button — hold to raise)
  if (param.asInt() == 1) {
    digitalWrite(RELAY_FORK_UP,   LOW);   // Relay ON  → motor UP
    digitalWrite(RELAY_FORK_DOWN, HIGH);  // Relay OFF → no conflict
  } else {
    digitalWrite(RELAY_FORK_UP,   HIGH);  // Relay OFF → motor stops
  }
}

BLYNK_WRITE(V5) {          // Fork DOWN (PUSH button — hold to lower)
  if (param.asInt() == 1) {
    digitalWrite(RELAY_FORK_DOWN, LOW);   // Relay ON  → motor DOWN
    digitalWrite(RELAY_FORK_UP,   HIGH);  // Relay OFF → no conflict
  } else {
    digitalWrite(RELAY_FORK_DOWN, HIGH);  // Relay OFF → motor stops
  }
}

// ── Optional: runs once after Blynk connects ──────────────────────────────
BLYNK_CONNECTED() {
  Serial.println("Blynk connected!");
  // Sync all virtual pins to restore state after reconnect
  Blynk.syncAll();
}

// ═══════════════════════════════════════════════════════════════════════════
//  SETUP & LOOP
// ═══════════════════════════════════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== IoT Fork Lifter Booting ===");

  // L298N drive pins
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopDrive();

  // Relay pins — initialise HIGH (relay OFF = motor stopped)
  pinMode(RELAY_FORK_UP,   OUTPUT);
  pinMode(RELAY_FORK_DOWN, OUTPUT);
  digitalWrite(RELAY_FORK_UP,   HIGH);
  digitalWrite(RELAY_FORK_DOWN, HIGH);

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
}
