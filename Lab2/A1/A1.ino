void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void busyWait(unsigned long ms) {
  unsigned long delay = millis() + ms;  // Current time in ms + delay in ms
  while (millis() < delay) {
    // Do nothing
  }
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // Turn the LED on
  busyWait(3000);                // Wait for 3 seconds (busy-waiting)
  digitalWrite(LED_BUILTIN, LOW);   // Turn the LED off
  busyWait(1000);                // Wait for 1 second (busy-waiting)
}
