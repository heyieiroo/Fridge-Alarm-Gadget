#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_NeoPixel.h>

#define PIN_TMP36 A0		// pin senzor temperatura
#define PIN_PIR 2			// pin senzor de miscare
#define PIN_BUTON 3			// pin pentru butonul de Snooze
#define PIN_NEOPIXEL 6		// pin pentru LED Strip
#define PIN_BUZZER 9		// pin pentru piezo

#define NUM_PIXELS 10
#define TEMP_MAX 8.0
#define TIMP_ALARMA 120000	// 2 minute pentru uz real
// #define TIMP_ALARMA 5000  // 5 secunde pentru testare

LiquidCrystal_I2C lcd(0x27, 16, 2);
Adafruit_NeoPixel strip(NUM_PIXELS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

unsigned long timpDepasire = 0;
bool estePreaCald = false;
bool alarmaSnoozed = false;
int stareMiscare = LOW;

void setup() {
	Serial.begin(9600);

	pinMode(PIN_PIR, INPUT);
	pinMode(PIN_BUZZER, OUTPUT);

	pinMode(PIN_BUTON, INPUT_PULLUP);

	strip.begin();
	strip.setBrightness(127);	// setam brightness-ul la 50% pentru a reduce din consum
	strip.show();

	lcd.init();
	lcd.backlight();
	lcd.setCursor(0, 0);
}

void loop() {
	// citirea temperaturii
	int valoareAnalogica = analogRead(PIN_TMP36);
	float tensiune = valoareAnalogica * (5.0 / 1023.0);
	float temperatura = (tensiune - 0.5) * 100.0;

	// afisarea temperaturii
	lcd.setCursor(0, 0);
	lcd.print("Temp:");
	lcd.print(temperatura, 1);
	lcd.print(" C ");
	if (temperatura > TEMP_MAX) {
		// arata in real-time daca temperatura e prea mare
		lcd.print("^^^^^");
	} else {
		lcd.print("-----");
	}

	// logica LED-urilor
	stareMiscare = digitalRead(PIN_PIR);

	if (stareMiscare == HIGH) {
		for(int i = 0; i < NUM_PIXELS; i++) {
			strip.setPixelColor(i, strip.Color(255, 255, 255));
		}
		strip.show();
	} else {
		strip.clear();
		strip.show();
	}

	// citirea butonului pentru snooze
	if (digitalRead(PIN_BUTON) == LOW) {
		alarmaSnoozed = true; // activam flag-ul de mutire
	}

	// logica alarmei
	if (temperatura > TEMP_MAX) {
		if (!estePreaCald) {
			estePreaCald = true;
			timpDepasire = millis();
		} else {
			// daca a expirat timpul
			if (millis() - timpDepasire >= TIMP_ALARMA) {
				if (!alarmaSnoozed) {
					// suna alarma doar daca nu am apasat butonul
					if (stareMiscare == HIGH) {
						tone(PIN_BUZZER, 1000);
						lcd.setCursor(0, 1);
						lcd.print("USA DESCHISA    ");
					}
					else {
						tone(PIN_BUZZER, 1000);
						lcd.setCursor(0, 1);
						lcd.print("FARA CURENT     ");
					}
				} else {
					// alarma a fost mutita de la buton
					noTone(PIN_BUZZER);
					lcd.setCursor(0, 1);
					lcd.print("ALARMA OPRITA   ");
				}
			}
		}
	} else {
		// temperatura a scazut sub 8 grade
		estePreaCald = false;
		alarmaSnoozed = false;
		noTone(PIN_BUZZER);
		lcd.setCursor(0, 1);
		lcd.print("Sistem OK       ");
	}

	delay(100);
}