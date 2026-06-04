#include "globals.h"
#include "config.h"
#include <Wire.h>

Preferences prefs;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

String ssid = "";
String senha = "";

bool wifiApagando = false;
unsigned long ultimoTempoTroca = 0;
unsigned long ultimoTempoReconexao = 0;
unsigned long ultimoPing = 0;
unsigned long tempoInicioConexao = 0;

bool telaAtualizada = false;
bool tentandoReconectar = false;
bool conectadoAnterior = true;
bool primeiraConexao = true;
bool conectadoInternet = false;

bool tempoDeAguardarConexao = true;
int contadorDesconexoes = 0;

BLEServer *servidorBLE = NULL;
BLECharacteristic *caracteristicaTX = NULL;
BLECharacteristic *caracteristicaRX = NULL;
bool dispositivoConectado = false;

ModoConfig modoConfig = ESPERANDO_COMANDO;

String bufferRecebido = "";
String novoSSID = "";
String novaSenha = "";
