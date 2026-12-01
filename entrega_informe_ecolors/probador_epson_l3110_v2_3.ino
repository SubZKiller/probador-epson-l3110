// ================================================================
// PROBADOR DE BOLSILLO EPSON L3110 / FA04000 - FIRMWARE v2.3
// Calibrado con J, JS y A (promedio 16 muestras ADC):
// - P19 (nom 616 mV) y P20 (nom 689 mV):
//     * SANO:        |dif| <= 8 mV
//     * RECUPERABLE: |dif| entre 9 y 15 mV
//     * PELIGRO:     |dif| > 15 mV (ej. caso -45 mV en P20)
// - Cualquier parametro fuera >= 40 mV (P5..P21 o P2*) se muestra
//   directamente en la pantalla OLED con su pin, valor y delta mV.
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

const int PIN_ADC_1   = 34; // Pin 1 del flex (+ R1 3.3k a 3V3)
const int PIN_ADC_2   = 35; // Pin 2 del flex (cable cafe)
const int PIN_CTRL_P2 = 5;  // D5 (cable negro) + R2 3.3k hacia D35

const int NUM_TEST_PINS = 20; // Pines 2..21
const int pinesFlex[NUM_TEST_PINS] = {
  35, 36, 39, 32, 33, 25, 26, 27, 14, 12, 13,
  23, 19, 18,
  -1, // Pin 16 desconectado (D5 reasignado a PIN_CTRL_P2)
  17, 16,
  4,  // Pin 19
  2,  // Pin 20
  3   // Pin 21
};

// Valores nominales calibrados con J, JS y A (0 = omitir en escaneo P1)
// En P8,P9,P10,P13,P15,P17 el piso sano es JS y el perfil nuevo J/A llega a 3124 mV.
const int nominalVsP1[NUM_TEST_PINS] = {
  0,    0,    0,    // P02, P03, P04 (INPUT_ONLY)
  3124, 3124, 3124, // P05, P06, P07
  2600, 2326, 2580, // P08, P09, P10 (piso JS; J/A = 3124)
  2980, 3124, 2604, // P11 (prom J/JS/A), P12, P13 (piso JS; J/A = 3124)
  3124, 2648, 0,    // P14, P15 (piso JS; J/A = 3124), P16 (desconectado)
  2655, 3124,       // P17 (piso JS; J/A = 3124), P18
  616,              // P19 (promedio J/JS/A)
  689,              // P20 (promedio J/JS/A)
  2983              // P21 (promedio J/JS/A)
};

const int IDX_P8  = 6;
const int IDX_P11 = 9;
const int IDX_P19 = 17;
const int IDX_P20 = 18;
const int IDX_P21 = 19;

// 5 pines de tierra bidireccionales del cabezal (P5, P7, P12, P14, P18)
const int NUM_GND_PINS = 5;
const int gndIndices[NUM_GND_PINS] = {3, 5, 10, 12, 16};

const int TOL_SANO_MV      = 8;   // <= 8 mV en P19/P20 = SANO
const int TOL_RECUP_MV     = 15;  // 9..15 mV en P19/P20 = RECUPERABLE; >15 mV = PELIGRO
const int UMBRAL_ALERTA_MV = 40;  // >= 40 mV de desvio en otros pines se muestra en OLED
const int UMBRAL_FUGA_MV   = 250; // >= 250 mV de caida en pines no-diodo = PELIGRO
const int UMBRAL_P2_INV_MV = 400; // >= 400 mV en inversa P2 = PELIGRO
const int ADC_MUESTRAS     = 16;  // Promedio para estabilizar lecturas ADC

int leerAdcPromediado(int pinAdc) {
  long suma = 0;
  for (int s = 0; s < ADC_MUESTRAS; s++) {
    suma += analogReadMilliVolts(pinAdc);
  }
  return (int)(suma / ADC_MUESTRAS);
}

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
  display.setCursor(10, 32);
  display.println("CAL 8/15mV v2.3");
  display.display();

  testConexionPadsInicio();
  delay(1000);
}

bool esPinSoloEntrada(int g) {
  return (g == -1 || g == 35 || g == 36 || g == 39);
}

void testConexionPadsInicio() {
  int vIdle = leerAdcPromediado(PIN_ADC_1);
  int fallos = 0;
  String listaFallos = "";

  for (int i = 0; i < NUM_TEST_PINS; i++) {
    int g = pinesFlex[i];
    int pinNum = i + 2;
    if (esPinSoloEntrada(g)) continue;
    pinMode(g, INPUT_PULLUP);
    delay(2);
    if (digitalRead(g) == LOW) {
      fallos++;
      listaFallos += "P" + String(pinNum) + " ";
    }
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("TEST PADS PCB v2.3");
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
    display.println("PADS PCB + R2: [OK]");
    display.println("Sano <=8 | Rec <=15mV");
  }
  display.display();
}

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  pixel.setPixelColor(0, pixel.Color(r, g, b));
  pixel.show();
}

void restablecerPines() {
  pinMode(PIN_CTRL_P2, INPUT);
  for (int i = 0; i < NUM_TEST_PINS; i++) {
    int g = pinesFlex[i];
    if (g == -1) continue;
    if (!esPinSoloEntrada(g)) {
      pinMode(g, INPUT_PULLUP);
    } else {
      pinMode(g, INPUT);
    }
  }
}

void ponerTodosEnInput() {
  pinMode(PIN_CTRL_P2, INPUT);
  for (int i = 0; i < NUM_TEST_PINS; i++) {
    int g = pinesFlex[i];
    if (g != -1) pinMode(g, INPUT);
  }
}

int medirMilliVolts(int gpioControl) {
  if (esPinSoloEntrada(gpioControl)) return 3000;
  pinMode(gpioControl, OUTPUT);
  digitalWrite(gpioControl, LOW);
  delay(15);
  int mv = leerAdcPromediado(PIN_ADC_1);
  pinMode(gpioControl, INPUT_PULLUP);
  return mv;
}

// p2EsPositivo = true  -> Directa: D5(HIGH) -> R2 -> P2, gpioPin(LOW)
// p2EsPositivo = false -> Inversa: gpioPin(HIGH), D5(LOW) -> R2 -> P2
int medirP2VsPin(int gpioPin, bool p2EsPositivo) {
  ponerTodosEnInput();
  pinMode(PIN_CTRL_P2, OUTPUT);
  pinMode(gpioPin, OUTPUT);

  if (p2EsPositivo) {
    digitalWrite(PIN_CTRL_P2, HIGH);
    digitalWrite(gpioPin, LOW);
  } else {
    digitalWrite(PIN_CTRL_P2, LOW);
    digitalWrite(gpioPin, HIGH);
  }

  delay(15);
  int mv = leerAdcPromediado(PIN_ADC_2);

  pinMode(gpioPin, INPUT);
  pinMode(PIN_CTRL_P2, INPUT);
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

bool esPinGrupoSenal(int idx) {
  // Pines 8, 9, 10, 13, 15, 17 (en JS tienen caida natural; en J/A = 3124 mV)
  return (idx == 6 || idx == 7 || idx == 8 || idx == 11 || idx == 13 || idx == 15);
}

void loop() {
  String tierrasFaltantes = "";
  int gndConectados = verificarTierras(tierrasFaltantes);
  bool cabezalEnGnd = (gndConectados > 0);
  bool faltaTierra = (gndConectados > 0 && gndConectados < NUM_GND_PINS);

  int lecturas[NUM_TEST_PINS];
  int pinFuga = -1, mvFuga = 0, difFuga = 0;
  int pinAlerta = -1, mvAlerta = 0, difAlerta = 0; // Peor desvio >= 40 mV fuera de P19/P20

  for (int i = 0; i < NUM_TEST_PINS; i++) {
    if (nominalVsP1[i] == 0) {
      lecturas[i] = 3000;
      continue;
    }
    lecturas[i] = medirMilliVolts(pinesFlex[i]);
    int pinNum = i + 2;

    if (i != IDX_P19 && i != IDX_P20) {
      int dif = lecturas[i] - nominalVsP1[i]; // negativo = caida

      // Fuga fuerte (>= 250 mV bajo el piso sano) = PELIGRO
      if (dif <= -UMBRAL_FUGA_MV && pinFuga == -1) {
        pinFuga = pinNum;
        mvFuga = lecturas[i];
        difFuga = dif;
      }

      // Detectar cualquier desvio >= 40 mV en pines no-diodo:
      // - En grupo senal (P8,9,10,13,15,17) entre JS y 3124 es normal; solo alertar si cae <= -40 bajo JS.
      // - En P5,6,7,11,12,14,18,21 alertar si |dif| >= 40 mV (ej. P11 -69mV o P21 +141mV).
      bool fuera40 = esPinGrupoSenal(i) ? (dif <= -UMBRAL_ALERTA_MV) : (abs(dif) >= UMBRAL_ALERTA_MV);
      if (fuera40 && abs(dif) > abs(difAlerta)) {
        pinAlerta = pinNum;
        mvAlerta = lecturas[i];
        difAlerta = dif;
      }
    }
  }

  // Prioridad maxima: caida >= 250 mV en Pin 21
  int dif21 = lecturas[IDX_P21] - nominalVsP1[IDX_P21];
  if (dif21 <= -UMBRAL_FUGA_MV) {
    pinFuga = 21;
    mvFuga = lecturas[IDX_P21];
    difFuga = dif21;
  }

  // Pruebas de Pin 2 (D35 cafe) via R2 3.3k desde D5 (negro)
  int vP2_Inv20  = medirP2VsPin(pinesFlex[IDX_P20], false);
  int vP2_Dir20  = medirP2VsPin(pinesFlex[IDX_P20], true);
  int vP2_Inv19  = medirP2VsPin(pinesFlex[IDX_P19], false);
  int vP2_Dir19  = medirP2VsPin(pinesFlex[IDX_P19], true);
  int vP2_InvGnd = medirP2VsPin(pinesFlex[gndIndices[0]], false);
  int vP2_DirGnd = medirP2VsPin(pinesFlex[gndIndices[0]], true);
  restablecerPines();

  int p2FugaPin = -1, p2FugaMv = 0;
  if (vP2_Inv20 >= UMBRAL_P2_INV_MV) {
    p2FugaPin = 20;
    p2FugaMv = vP2_Inv20;
  } else if (vP2_Inv19 >= UMBRAL_P2_INV_MV) {
    p2FugaPin = 19;
    p2FugaMv = vP2_Inv19;
  }

  // Verificar desvios >= 40 mV tambien en las lecturas de P2
  String p2AlertaNombre = "";
  int p2AlertaMv = 0, p2AlertaDif = 0;
  struct { const char* nombre; int val; int nom; } p2Checks[6] = {
    {"P2I20", vP2_Inv20, 142},
    {"P2I19", vP2_Inv19, 143},
    {"P2IG",  vP2_InvGnd, 142},
    {"P2D20", vP2_Dir20, 3124},
    {"P2D19", vP2_Dir19, 3124},
    {"P2DG",  vP2_DirGnd, 3124}
  };
  for (int k = 0; k < 6; k++) {
    int d = p2Checks[k].val - p2Checks[k].nom;
    if (abs(d) >= UMBRAL_ALERTA_MV && abs(d) > abs(p2AlertaDif)) {
      p2AlertaNombre = p2Checks[k].nombre;
      p2AlertaMv = p2Checks[k].val;
      p2AlertaDif = d;
    }
  }

  int v8  = lecturas[IDX_P8];
  int v11 = lecturas[IDX_P11];
  int v19 = lecturas[IDX_P19];
  int v20 = lecturas[IDX_P20];
  int v21 = lecturas[IDX_P21];

  if (!cabezalEnGnd && pinFuga == -1 && p2FugaPin == -1) {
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

  int dif19 = v19 - nominalVsP1[IDX_P19]; // vs 616
  int dif20 = v20 - nominalVsP1[IDX_P20]; // vs 689
  int abs19 = abs(dif19);
  int abs20 = abs(dif20);

  bool diodosSano    = (abs19 <= TOL_SANO_MV && abs20 <= TOL_SANO_MV);
  bool diodosPeligro = (abs19 > TOL_RECUP_MV || abs20 > TOL_RECUP_MV);
  bool tieneAlerta40 = (pinAlerta != -1 || p2AlertaNombre != "");

  String estadoStr = "RECUPERABLE";
  if (pinFuga != -1 || p2FugaPin != -1 || faltaTierra || diodosPeligro) {
    estadoStr = "PELIGRO";
  } else if (diodosSano && !tieneAlerta40) {
    estadoStr = "SANO";
  }

  String alertaStr = "OK";
  if (pinAlerta != -1) {
    alertaStr = "P" + String(pinAlerta) + ":" + String(difAlerta) + "mV";
  } else if (p2AlertaNombre != "") {
    alertaStr = p2AlertaNombre + ":" + String(p2AlertaDif) + "mV";
  }

  Serial.printf("P19:%d(%+d) | P20:%d(%+d) | P11:%d | P21:%d | GND:%d/%d | Alerta:%s\n",
                v19, dif19, v20, dif20, v11, v21, gndConectados, NUM_GND_PINS, alertaStr.c_str());

  Serial.printf("LOG|%s|GND:%d/%d|", estadoStr.c_str(), gndConectados, NUM_GND_PINS);
  for (int i = 0; i < NUM_TEST_PINS; i++) {
    if (nominalVsP1[i] == 0) continue;
    Serial.printf("P%d:%d,", i + 2, lecturas[i]);
  }
  Serial.printf("P2I20:%d,P2D20:%d,P2I19:%d,P2D19:%d,P2IG:%d,P2DG:%d,\n",
                vP2_Inv20, vP2_Dir20, vP2_Inv19, vP2_Dir19, vP2_InvGnd, vP2_DirGnd);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  if (estadoStr == "PELIGRO") {
    setColor(255, 0, 0); // ROJO
    display.println("ESTADO: !PELIGRO!");
    display.println("---------------------");
    if (p2FugaPin != -1) {
      display.printf("FUGA P2<->P%d:%dmV\n", p2FugaPin, p2FugaMv);
    } else if (pinFuga != -1) {
      display.printf("FUGA P%d:%d(%+d)\n", pinFuga, mvFuga, difFuga);
    } else if (faltaTierra) {
      display.print("FALTA GND: ");
      display.println(tierrasFaltantes);
    } else if (abs20 >= abs19) {
      display.printf("P20 FUERA:%d(%+dmV)\n", v20, dif20);
    } else {
      display.printf("P19 FUERA:%d(%+dmV)\n", v19, dif19);
    }
    display.printf("P19:%d(%+d) mV\n", v19, dif19);
    display.printf("P20:%d(%+d) mV\n", v20, dif20);
    if (pinAlerta != -1) {
      display.printf("ALERT P%d:%d(%+dmV)\n", pinAlerta, mvAlerta, difAlerta);
    } else if (p2AlertaNombre != "" && p2FugaPin == -1) {
      display.printf("%s:%d(%+dmV)\n", p2AlertaNombre.c_str(), p2AlertaMv, p2AlertaDif);
    } else {
      display.println("NO RECUPERABLE!");
    }
  }
  else if (estadoStr == "SANO") {
    setColor(0, 255, 0); // VERDE
    display.println("ESTADO: CABEZAL SANO");
    display.println("---------------------");
    display.printf("P19:%d(%+d) mV\n", v19, dif19);
    display.printf("P20:%d(%+d) mV\n", v20, dif20);
    display.printf("P11:%d P21:%d\n", v11, v21);
    display.printf("P2I20:%d P8:%d\n", vP2_Inv20, v8);
    display.println("Listo para imprimir!");
  }
  else {
    setColor(255, 200, 0); // AMARILLO
    display.println("ESTADO: RECUPERABLE");
    display.println("---------------------");
    display.printf("P19:%d(%+d) mV\n", v19, dif19);
    display.printf("P20:%d(%+d) mV\n", v20, dif20);
    if (pinAlerta != -1) {
      display.printf("DESV P%d:%d(%+dmV)\n", pinAlerta, mvAlerta, difAlerta);
    } else if (p2AlertaNombre != "") {
      display.printf("%s:%d(%+dmV)\n", p2AlertaNombre.c_str(), p2AlertaMv, p2AlertaDif);
    } else {
      display.printf("P11:%d P21:%d\n", v11, v21);
    }
    display.println("Lavar / Revisar pin");
  }

  display.display();
  delay(1500);
}
