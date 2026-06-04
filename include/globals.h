#pragma once

#include <Arduino.h>
#include <Preferences.h>
#include <Adafruit_SSD1306.h>
#include <BLEServer.h>

extern Preferences prefs;

extern Adafruit_SSD1306 display;

extern String ssid;
extern String senha;

extern bool wifiApagando;
extern unsigned long ultimoTempoTroca;
extern unsigned long ultimoTempoReconexao;
extern unsigned long ultimoPing;
extern unsigned long tempoInicioConexao;

extern bool telaAtualizada;
extern bool tentandoReconectar;
extern bool conectadoAnterior;
extern bool primeiraConexao;
extern bool conectadoInternet;

extern bool tempoDeAguardarConexao;
extern int contadorDesconexoes;

extern BLEServer *servidorBLE;
extern BLECharacteristic *caracteristicaTX;
extern BLECharacteristic *caracteristicaRX;
extern bool dispositivoConectado;

enum ModoConfig
{
    ESPERANDO_COMANDO,
    ESPERANDO_SSID,
    ESPERANDO_SENHA
};

extern ModoConfig modoConfig;

extern String bufferRecebido;
extern String novoSSID;
extern String novaSenha;
