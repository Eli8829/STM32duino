
#include <Arduino.h>
#include <FastLED.h>

// Configuracion de la tira LED
#define DATA_PIN    5
#define NUM_LEDS    60
#define BRIGHTNESS  120
#define LED_TYPE    WS2818
#define COLOR_ORDER GRB

// Arreglo de LEDs
CRGB leds[NUM_LEDS];

// Variables de animacion
uint8_t hue = 0;
uint8_t efecto = 0;

unsigned long tiempoAnterior = 0;
const unsigned long intervalo = 20;

// ------------------------------------------------
// Efecto 1: Arcoiris en movimiento
// ------------------------------------------------
void arcoiris() {
    fill_rainbow(leds, NUM_LEDS, hue, 7);
    hue++;
    FastLED.show();
}

// ------------------------------------------------
// Efecto 2: Luces que recorren la tira
// ------------------------------------------------
void lucesMoviles() {

    fadeToBlackBy(leds, NUM_LEDS, 35);

    static uint16_t posicion = 0;

    leds[posicion] = CHSV(hue, 255, 255);

    posicion++;

    if (posicion >= NUM_LEDS) {
        posicion = 0;
        hue += 40;
    }

    FastLED.show();
}

// ------------------------------------------------
// Efecto 3: Transicion de colores
// ------------------------------------------------
void transicionColores() {

    static uint8_t color = 0;

    fill_solid(leds, NUM_LEDS, CHSV(color, 255, 255));

    color++;

    FastLED.show();
}

// ------------------------------------------------
// Configuracion inicial
// ------------------------------------------------
void setup() {

    Serial.begin(115200);

    FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(
        leds, NUM_LEDS
    );

    FastLED.setBrightness(BRIGHTNESS);

    FastLED.clear();
    FastLED.show();

    Serial.println("Tira LED iniciada");
}

// ------------------------------------------------
// Bucle principal
// ------------------------------------------------
void loop() {

    unsigned long tiempoActual = millis();

    if (tiempoActual - tiempoAnterior >= intervalo) {

        tiempoAnterior = tiempoActual;

        switch (efecto) {

            case 0:
                arcoiris();
                break;

            case 1:
                lucesMoviles();
                break;

            case 2:
                transicionColores();
                break;
        }
    }

    // Cambiar de efecto cada 10 segundos
    static unsigned long cambioEfecto = 0;

    if (tiempoActual - cambioEfecto >= 10000) {

        cambioEfecto = tiempoActual;

        efecto++;

        if (efecto > 2) {
            efecto = 0;
        }

        Serial.print("Efecto actual: ");
        Serial.println(efecto);
    }
}
