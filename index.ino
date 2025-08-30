#include <Fuzzy.h>

// PIN Configuration
#define RELAY_PH_UP   25
#define RELAY_PH_DOWN 26
#define RELAY_NUTRISI_A 27
#define RELAY_NUTRISI_B 14

// Sensor
#define PH_SENSOR_PIN A0
#define TDS_SENSOR_PIN A1

// Fuzzy Logic Objects
Fuzzy *fuzzy_ph = new Fuzzy();
Fuzzy *fuzzy_tds = new Fuzzy();

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PH_UP, OUTPUT);
  pinMode(RELAY_PH_DOWN, OUTPUT);
  pinMode(RELAY_NUTRISI_A, OUTPUT);
  pinMode(RELAY_NUTRISI_B, OUTPUT);
  
  digitalWrite(RELAY_PH_UP, HIGH);
  digitalWrite(RELAY_PH_DOWN, HIGH);
  digitalWrite(RELAY_NUTRISI_A, HIGH);
  digitalWrite(RELAY_NUTRISI_B, HIGH);

  // pH Fuzzy Sets and Rules
  FuzzySet *low_ph = new FuzzySet(0, 0, 5.5, 6.0);
  fuzzy_ph->addFuzzySet(low_ph);
  FuzzySet *ideal_ph = new FuzzySet(5.5, 6.0, 6.5, 7.0);
  fuzzy_ph->addFuzzySet(ideal_ph);
  FuzzySet *high_ph = new FuzzySet(6.5, 7.0, 14.0, 14.0);
  fuzzy_ph->addFuzzySet(high_ph);
  
  FuzzySet *add_ph_up = new FuzzySet(0, 0, 50, 100);
  fuzzy_ph->addFuzzySet(add_ph_up);
  FuzzySet *add_ph_down = new FuzzySet(0, 0, 50, 100);
  fuzzy_ph->addFuzzySet(add_ph_down);

  FuzzyRule *rule1_ph = new FuzzyRule(low_ph, add_ph_up);
  fuzzy_ph->addFuzzyRule(rule1_ph);
  FuzzyRule *rule2_ph = new FuzzyRule(high_ph, add_ph_down);
  fuzzy_ph->addFuzzyRule(rule2_ph);
  
  // TDS Fuzzy Sets and Rules
  FuzzySet *low_tds = new FuzzySet(0, 0, 700, 900);
  fuzzy_tds->addFuzzySet(low_tds);
  FuzzySet *ideal_tds = new FuzzySet(800, 1000, 1200, 1400);
  fuzzy_tds->addFuzzySet(ideal_tds);
  FuzzySet *high_tds = new FuzzySet(1300, 1500, 2000, 2000);
  fuzzy_tds->addFuzzySet(high_tds);

  FuzzySet *add_nutrisi = new FuzzySet(0, 0, 50, 100);
  fuzzy_tds->addFuzzySet(add_nutrisi);

  FuzzyRule *rule1_tds = new FuzzyRule(low_tds, add_nutrisi);
  fuzzy_tds->addFuzzyRule(rule1_tds);
}

void loop() {
  float current_ph = analogRead(PH_SENSOR_PIN) * (14.0 / 4095.0);
  float current_tds = analogRead(TDS_SENSOR_PIN) * (2000.0 / 4095.0);

  // PH Control
  fuzzy_ph->setInput("pH", current_ph);
  fuzzy_ph->run();
  float ph_up_output = fuzzy_ph->getOutput("add_ph_up");
  float ph_down_output = fuzzy_ph->getOutput("add_ph_down");

  if (ph_up_output > 50) {
    digitalWrite(RELAY_PH_UP, LOW);
    delay(1000);
    digitalWrite(RELAY_PH_UP, HIGH);
  } else if (ph_down_output > 50) {
    digitalWrite(RELAY_PH_DOWN, LOW);
    delay(1000);
    digitalWrite(RELAY_PH_DOWN, HIGH);
  }

  // TDS Control
  fuzzy_tds->setInput("TDS", current_tds);
  fuzzy_tds->run();
  float nutrisi_output = fuzzy_tds->getOutput("add_nutrisi");

  if (nutrisi_output > 50) {
    digitalWrite(RELAY_NUTRISI_A, LOW);
    digitalWrite(RELAY_NUTRISI_B, LOW);
    delay(1000);
    digitalWrite(RELAY_NUTRISI_A, HIGH);
    digitalWrite(RELAY_NUTRISI_B, HIGH);
  }

  delay(600000); // Wait for 10 minutes before next check
}
