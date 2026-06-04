#pragma once

// ======================== WIFI ========================
#define SSID_DEFAULT  "ZAT"
#define SENHA_DEFAULT "zatino123"

// ======================== DISPLAY ========================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C

// ======================== I2C ========================
#define I2C_SDA_PIN 8
#define I2C_SCL_PIN 9

// ======================== BLE UUID ========================
#define UUID_SERVICO "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define UUID_CARACTERISTICA_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"
#define UUID_CARACTERISTICA_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"

// ======================== TIMERS ========================
const unsigned long intervaloTroca = 3000;
const unsigned long intervaloReconexao = 5000;
const unsigned long intervaloPing = 10000;
const unsigned long tempoMaximoInicial = 8000;
