// CAMBIO DIGITALIZACIÓN HECHO

#include <SPI.h>
#include <RadioLib.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LORA_SCK   5
#define LORA_MISO  3
#define LDR        16
#define LORA_MOSI  6
#define LORA_CS    7
#define LORA_DIO1  33
#define LORA_RST   8
#define LORA_BUSY  34

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
int NumMensaje = 1;

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT,
  &Wire, OLED_RESET
);

SX1262 radio = new Module(
  LORA_CS, LORA_DIO1, LORA_RST, LORA_BUSY
);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("No se detecta la pantalla OLED");
    while (true) delay(100);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Nodo LoRa 07");
  display.println("Iniciando...");
  display.display();

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI);

  int estado = radio.begin(868.0);

  pinMode(LDR, INPUT);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Nodo LoRa 07");

  if (estado == RADIOLIB_ERR_NONE) {
    display.println("LoRa: Correcto");
  } else {
    display.println("LoRa: ERROR");
    display.print("Codigo: ");
    display.println(estado);
  }

  display.display();
  
}

void loop() {
  int InfoLDR = analogRead(LDR);
  String mensaje = "Nodo07;" + String(NumMensaje);

  int estado2 = radio.transmit(mensaje);

  display.clearDisplay();
  display.setCursor(0, 0);

  display.println("NODO LORA 07");
  
  display.print("Valor LDR: ");
  display.println(InfoLDR);

  display.println("Mensaje:");
  display.println(mensaje);

  display.println("Numero mensaje:");
  display.println(NumMensaje++);

  if (estado2 == RADIOLIB_ERR_NONE) {
    display.println("TX: ENVIADO");
  } else {
    display.println("TX: ERROR");
    display.print("Cod: ");
    display.println(estado2);
  }

  display.display();

  Serial.println(mensaje);
delay(2000);
}