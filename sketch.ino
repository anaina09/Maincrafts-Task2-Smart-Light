const int LDR_PIN = A0;
const int LED_PIN = 13;

const float ON_BELOW_LUX  = 100;
const float OFF_ABOVE_LUX = 120;

const float GAMMA = 0.7;
const float RL10 = 50;

bool ledOn = false;

float readLux() {
  int raw = analogRead(LDR_PIN);
  float voltage = raw / 1024.0 * 5.0;
  float resistance = 2000 * voltage / (1 - voltage / 5);
  return pow(RL10 * 1e3 * pow(10, GAMMA) / resistance, 1 / GAMMA);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Smart Light System Started");
}

void loop() {
  float lux = readLux();

  if (lux < ON_BELOW_LUX) {
    ledOn = true;
  } else if (lux > OFF_ABOVE_LUX) {
    ledOn = false;
  }
  digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

  Serial.print("Light: ");
  Serial.print(lux);
  Serial.print(" lux  |  LED: ");
  Serial.println(ledOn ? "ON (dark)" : "OFF (bright)");

  delay(1000);
}
