#include <Arduino.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>
#include <FastLED.h>

// Wemos D1 mini:
// D6 (GPIO12) <- TX плеера
// D7 (GPIO13) -> RX плеера (желательно через резистор 1 кОм)
static const uint8_t PIN_MP3_RX = D6;
static const uint8_t PIN_MP3_TX = D7;

// Пин управления светодиодной лентой (зелёный провод DATA)
static const uint8_t PIN_LED_DATA = D5;
static const uint16_t LED_COUNT = 10;     // Укажи количество светодиодов / групп WS2811
static const uint8_t LED_BRIGHTNESS = 120; // Яркость от 0 до 255

CRGB leds[LED_COUNT];

SoftwareSerial mp3Serial(PIN_MP3_RX, PIN_MP3_TX);
DFRobotDFPlayerMini player;

void turnOnLedStrip() {
  fill_solid(leds, LED_COUNT, CRGB(255, 180, 90)); // Тёплый свет
  FastLED.show();
}

void setup() {
  Serial.begin(115200);
  delay(1500); // Даём модулям и SD-карте время на старт

  // Инициализация и включение светодиодной ленты
  FastLED.addLeds<WS2811, PIN_LED_DATA, GRB>(leds, LED_COUNT);
  FastLED.setBrightness(LED_BRIGHTNESS);
  turnOnLedStrip();

  Serial.println();
  Serial.println(F("=== ТЕСТ РАБОТОСПОСОБНОСТИ DFPLAYER MINI ==="));

  mp3Serial.begin(9600);
  Serial.println(F("[1/3] Проверка связи по UART..."));

  // Пробуем без строгого ACK и без программного сброса, чтобы меньше ловить ложные таймауты
  if (!player.begin(mp3Serial, /*isACK=*/false, /*doReset=*/false)) {
    Serial.println(F("РЕЗУЛЬТАТ: Связь с DFPlayer не установлена."));
    Serial.println(F("Проверь: питание 5V/GND, перекрёст TX/RX и контакты."));
    return;
  }

  Serial.println(F("РЕЗУЛЬТАТ: Модуль ответил по UART."));

  Serial.println(F("[2/3] Установка громкости (20 из 30)..."));
  player.volume(20);
  delay(300);

  Serial.println(F("[3/3] Попытка воспроизвести 1-й трек..."));
  player.play(1); // Запускает 1-й файл из корня SD-карты
}

void loop() {
  yield();

  // Выводим любые входящие сообщения от плеера, чтобы видеть реальную картину
  if (player.available()) {
    uint8_t type = player.readType();
    int value = player.read();

    Serial.print(F("Событие от плеера -> тип: "));
    Serial.print(type);
    Serial.print(F(", значение: "));
    Serial.println(value);
  }
}