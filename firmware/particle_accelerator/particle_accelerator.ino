// =====================================================================
//  Electromagnetic Particle Accelerator - Arduino Mega 2560 firmware
//  4 coil stages fired by IRLZ44N MOSFETs, triggered by IR sensors.
//  The firing level (1-20) is received over serial from the Node-RED SCADA.
// =====================================================================

// --- 1. PIN DEFINITIONS ---
const int NUM_ETAPAS = 4;                               // number of acceleration stages
const int pinesMosfet[NUM_ETAPAS] = {2, 3, 4, 5};      // MOSFET gate pins (one per coil)
const int pinesSensor[NUM_ETAPAS] = {23, 25, 27, 29};  // IR sensor pins (one per coil)

// --- 2. SCADA VARIABLES AND TIMING ---
const unsigned long tiempoTotalUs = 15000; // total firing window: 15 milliseconds

int nivelVelocidad = 20;  // current speed level (1-20)
int numPulsos = 1;        // number of pulses inside the 15 ms window

// 20 levels [Level 1, Level 2, ... Level 20]
// Level 1  = 500 pulses (33.3 kHz)  -> lowest average current, slowest
// Level 20 = 1 pulse   (0 Hz)       -> coil on for the whole window, fastest
const int mapaPulsos[20] = {
  500, 450, 400, 350, 300, 250, 200, 150, 100, 75,
  50,  35,  25,  15,  10,  7,   5,   3,   2,   1
};

// Remembers whether each stage has already fired for the current pass of the ball
bool yaDisparado[NUM_ETAPAS] = {false, false, false, false};

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(10);

  for (int i = 0; i < NUM_ETAPAS; i++) {
    pinMode(pinesMosfet[i], OUTPUT);
    digitalWrite(pinesMosfet[i], LOW);  // all coils off at start-up
    pinMode(pinesSensor[i], INPUT);
  }

  Serial.println("Cañón Magnético: SCADA 1-20 (Modo Control Frecuencia)");
  Serial.println("Introduce un nivel del 1 (Lento) al 20 (Rápido):");
}

void loop() {
  // --- Read a new level from the SCADA (e.g. "NIVEL:12\n") ---
  if (Serial.available() > 0) {
    int valorLeido = Serial.parseInt();
    while(Serial.available() > 0) Serial.read();  // discard the rest of the line

    if (valorLeido >= 1 && valorLeido <= 20) {
      nivelVelocidad = valorLeido;

      numPulsos = mapaPulsos[nivelVelocidad - 1];

      Serial.print("SCADA -> Nivel: ");
      Serial.print(nivelVelocidad);
      Serial.print(" | Pulsos calculados: ");
      Serial.println(numPulsos);
    }
  }

  // --- FIRING LOGIC PER STAGE ---
  for (int i = 0; i < NUM_ETAPAS; i++) {

    // The IR sensor output goes LOW when the ball is detected
    bool bolaDetectada = (digitalRead(pinesSensor[i]) == LOW);

    if (bolaDetectada && !yaDisparado[i]) {

      // Split the 15 ms window into alternating ON/OFF segments
      int numSegmentos = (2 * numPulsos) - 1;
      unsigned long tiempoPorSegmento = tiempoTotalUs / numSegmentos;

      for (int paso = 0; paso < numSegmentos; paso++) {
        if (paso % 2 == 0) {
          digitalWrite(pinesMosfet[i], HIGH);   // coil ON
        } else {
          digitalWrite(pinesMosfet[i], LOW);    // coil OFF
        }
        delayMicroseconds(tiempoPorSegmento);
      }

      digitalWrite(pinesMosfet[i], LOW);        // make sure the coil ends OFF
      yaDisparado[i] = true;

    }
    else if (!bolaDetectada) {
      yaDisparado[i] = false;                   // re-arm the stage once the ball has passed
    }
  }
}
