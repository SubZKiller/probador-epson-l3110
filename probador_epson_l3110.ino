// ================================================================
// PROBADOR DE BOLSILLO EPSON L3110 / FA04000 - FIRMWARE v2.0
// Calibrado con cabezal sano real (recuperable max +-10% +-20mV)
// Pantalla OLED 0.96" SSD1306 + LED WS2812B + 21 Pines
// ================================================================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_NeoPixel.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define PIN_WS2812B 15
#define NUM_LEDS    1
Adafruit_NeoPixel pixel(NUM_LEDS, PIN_WS2812B, NEO_GRB + NEO_KHZ800);

const int PIN_ADC_1 = 34; // Pin 1 del flex (+ Resistencia 3.3k a 3V3)

const int NUM_TEST_PINS = 20; // Pines 2..21
const int pinesFlex[NUM_TEST_PINS] = {
  35, 36, 39, 32, 33, 25, 26, 27, 14, 12, 13,
  23, 19, 18, 5, 17, 16,
  4,  // Pin 19
  2,  // Pin 20
  3   // Pin 21
};

// Valores nominales en mV medidos vs Pin 1 en cabezal sano (0 = INPUT_ONLY)
const int nominalVsP1[NUM_TEST_PINS] = {
  0,    0,    0,    // P02, P03, P04 (INPUT_ONLY)
  3124, 3124, 3124, // P05, P06, P07
  2535, 2122, 2503, // P08, P09, P10
  2989, 3124, 2548, // P11, P12, P13
  3124, 2604, 3124, // P14, P15, P16
  2611, 3124,       // P17, P18
  613,              // P19
  695,              // P20
  2989              // P21
};

const int IDX_P8  = 6;
const int IDX_P19 = 17;
const int IDX_P20 = 18;
const int IDX_P21 = 19;

// Pines de tierra bidireccionales del cabezal (P5, P7, P12, P14, P16, P18)
const int NUM_GND_PINS = 6;
const int gndIndices[NUM_GND_PINS] = {3, 5, 10, 12, 14, 16};

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pixel.begin();
  pixel.setBrightness(60);
  setColor(0, 50, 150);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("Error OLED");
    for (;;);
  }

  restablecerPines();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(15, 16);
  display.println("PROBADOR L3110");
  display.setCursor(15, 32);
  display.println("TEST DE PADS...");
  display.display();

  testConexionPadsInicio();
  delay(1000);
}

void testConexionPadsInicio() {
  int vIdle = analogReadMilliVolts(PIN_ADC_1);
  int fallos = 0;
  String listaFallos = "";

  for (int i = 0; i < NUM_TEST_PINS; i++) {
    int g = pinesFlex[i];
    int pinNum = i + 2;
    if (g == 35 || g == 36 || g == 39) continue;
    pinMode(g, INPUT_PULLUP);
    delay(2);
    if (digitalRead(g) == LOW) {
      fallos++;
      listaFallos += "P" + String(pinNum) + " ";
    }
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("TEST DE PADS PCB");
  display.println("---------------------");
  display.printf("P1 (D34): %d mV\n", vIdle);
  if (vIdle < 1500) {
    setColor(255, 0, 0);
    display.println("ERR: R1 3.3k / D34!");
  } else if (fallos > 0) {
    setColor(255, 200, 0);
    display.printf("PADS EN CORTO (%d):\n", fallos);
    display.println(listaFallos);
  } else {
    setColor(0, 150, 80);
    display.println("21 PADS PCB: [OK]");
    display.println("Perfil +-10% listo");
  }
  display.display();
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  pixel.setPixelColor(0, pixel.Color(r, g, b));
  pixel.show();
}

void restablecerPines() {
  for (int i = 0; i < NUM_TEST_PINS; i++) {
    if (pinesFlex[i] != 35 && pinesFlex[i] != 36 && pinesFlex[i] != 39) {
      pinMode(pinesFlex[i], INPUT_PULLUP);
    } else {
      pinMode(pinesFlex[i], INPUT);
    }
  }
}

int medirMilliVolts(int gpioControl) {
  if (gpioControl == 35 || gpioControl == 36 || gpioControl == 39) return 3000;
  pinMode(gpioControl, OUTPUT);
  digitalWrite(gpioControl, LOW);
  delay(15);
  int mv = analogReadMilliVolts(PIN_ADC_1);
  pinMode(gpioControl, INPUT_PULLUP);
  return mv;
}

int verificarTierras(String &tierrasFaltantes) {
  restablecerPines();
  tierrasFaltantes = "";
  int refIdx = 0; // P5; si falla, reintenta con P12
  int conectados = 0;

  for (int intento = 0; intento < 2; intento++) {
    int gRef = pinesFlex[gndIndices[refIdx]];
    pinMode(gRef, OUTPUT);
    digitalWrite(gRef, LOW);
    delay(5);

    conectados = 1;
    tierrasFaltantes = "";
    for (int k = 0; k < NUM_GND_PINS; k++) {
      if (k == refIdx) continue;
      int gTest = pinesFlex[gndIndices[k]];
      int pinNum = gndIndices[k] + 2;
      if (digitalRead(gTest) == LOW) {
        conectados++;
      } else {
        tierrasFaltantes += "P" + String(pinNum) + " ";
      }
    }
    pinMode(gRef, INPUT_PULLUP);
    if (conectados > 1) break;
    refIdx = 2;
  }

  restablecerPines();
  return (conectados <= 1) ? 0 : conectados;
}

bool dentroDelRangoSano(int lectura, int nominal) {
  int minV = (nominal * 90) / 100 - 20;
  int maxV = (nominal * 110) / 100 + 20;
  return (lectura >= minV && lectura <= maxV);
}

void loop() {
  String tierrasFaltantes = "";
  int gndConectados = verificarTierras(tierrasFaltantes);
  bool cabezalEnGnd = (gndConectados > 0);
  bool faltaTierra = (gndConectados > 0 && gndConectados < NUM_GND_PINS);

  int lecturas[NUM_TEST_PINS];
  int pinFuga = -1, mvFuga = 0;
  int pinFueraTol = -1, mvFueraTol = 0;

  for (int i = 0; i < NUM_TEST_PINS; i++) {
    if (nominalVsP1[i] == 0) {
      lecturas[i] = 3000;
      continue;
    }
    lecturas[i] = medirMilliVolts(pinesFlex[i]);
    int pinNum = i + 2;

    if (i != IDX_P19 && i != IDX_P20) {
      // Prioridad: si CAE el voltaje (>= 250mV bajo el valor sano) = PELIGRO (ROJO).
      if (lecturas[i] < (nominalVsP1[i] - 250) && pinFuga == -1) {
        pinFuga = pinNum;
        mvFuga = lecturas[i];
      }
      // Si supera +10% +20mV respecto al sano (ej. P8 en 3124 vs 2535) = RECUPERABLE mostrando valor
      if (!dentroDelRangoSano(lecturas[i], nominalVsP1[i]) && pinFueraTol == -1) {
        pinFueraTol = pinNum;
        mvFueraTol = lecturas[i];
      }
    }
  }

  // Prioridad maxima: si el Pin 21 tiene cualquier caida (>= 250mV bajo 2989mV), siempre manda
  if (lecturas[IDX_P21] < (nominalVsP1[IDX_P21] - 250)) {
    pinFuga = 21;
    mvFuga = lecturas[IDX_P21];
  }

  int v8  = lecturas[IDX_P8];
  int v19 = lecturas[IDX_P19];
  int v20 = lecturas[IDX_P20];

  // Identificar si hay cabezal principalmente por continuidad de tierras (o fuga fuerte)
  if (!cabezalEnGnd && pinFuga == -1) {
    setColor(0, 50, 150);
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(15, 15);
    display.println("PROBADOR L3110");
    display.println("---------------------");
    display.setCursor(15, 32);
    display.println("ESPERANDO FLEX...");
    display.setCursor(10, 48);
    display.printf("GND:0/%d P19:%dmV\n", NUM_GND_PINS, v19);
    display.display();
    delay(300);
    return;
  }

  bool p19_sano = (v19 >= 590 && v19 <= 635); // Rango fino cabezal sano
  bool p20_sano = (v20 >= 670 && v20 <= 720);
  bool p19_recup = dentroDelRangoSano(v19, nominalVsP1[IDX_P19]); // Max +-10% +-20mV (532..694)
  bool p20_recup = dentroDelRangoSano(v20, nominalVsP1[IDX_P20]); // Max +-10% +-20mV (605..784)
  bool fueraDe10Porciento = (!p19_recup || !p20_recup);

  Serial.printf("P19:%d | P20:%d | P8:%d | GND:%d/%d | Fuga:P%d(%d) | Desvio:P%d(%d)\n",
                v19, v20, v8, gndConectados, NUM_GND_PINS, pinFuga, mvFuga, pinFueraTol, mvFueraTol);

  // Registro completo por pin (mV) para la tabla de validacion (Seccion 3)
  String estadoStr = "RECUPERABLE";
  if (pinFuga != -1 || faltaTierra || fueraDe10Porciento) estadoStr = "PELIGRO";
  else if (pinFueraTol == -1 && p19_sano && p20_sano) estadoStr = "SANO";

  Serial.printf("LOG|%s|GND:%d/6|", estadoStr.c_str(), gndConectados);
  for (int i = 0; i < NUM_TEST_PINS; i++) {
    if (nominalVsP1[i] == 0) continue;
    Serial.printf("P%d:%d,", i + 2, lecturas[i]);
  }
  Serial.println();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  if (pinFuga != -1 || faltaTierra || fueraDe10Porciento) {
    setColor(255, 0, 0); // ROJO
    display.setCursor(0, 0);
    display.println("ESTADO: ¡PELIGRO!");
    display.println("---------------------");
    if (pinFuga != -1) {
      display.printf("FUGA/CORTO: P%d\n", pinFuga);
      display.printf("Lectura: %d mV\n", mvFuga);
    } else if (faltaTierra) {
      display.println("FALTA TIERRA GND:");
      display.println(tierrasFaltantes);
    } else {
      display.println("19/20 >10% DESVIADOS");
    }
    display.printf("P19:%dmV P20:%dmV\n", v19, v20);
    display.println("NO RECUPERABLE!");
  }
  else if (pinFueraTol == -1 && p19_sano && p20_sano) {
    setColor(0, 255, 0); // VERDE
    display.setCursor(0, 0);
    display.println("ESTADO: CABEZAL SANO");
    display.println("---------------------");
    display.printf("P19:%d P20:%d mV\n", v19, v20);
    display.printf("P8: %d mV [OK]\n", v8);
    display.println("GND y Pines: [OK]");
    display.println("Listo para imprimir!");
  }
  else {
    setColor(255, 200, 0); // AMARILLO
    display.setCursor(0, 0);
    display.println("ESTADO: RECUPERABLE");
    display.println("---------------------");
    if (pinFueraTol != -1) {
      display.printf("DESVIO P%d: %dmV\n", pinFueraTol, mvFueraTol);
      display.printf("P8:%d (Sano:%d)\n", v8, nominalVsP1[pinFueraTol - 2]);
    } else {
      display.printf("P19:%d P20:%d mV\n", v19, v20);
      display.printf("P8: %d mV\n", v8);
    }
    display.println("Lavar en Ultrasonido");
  }

  display.display();
  delay(1500);
}
