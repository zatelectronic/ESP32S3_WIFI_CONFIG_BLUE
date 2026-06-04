#pragma once

void telaDeBoot();
void mostrarIndisponivel();
void telaConfigurarWiFi();
void telaSSID_OK();
void telaSenha_OK();
void telaWiFiApagado();
void telaBluetoothAtivo();
void mostrarStatusSinal();
void mostrarStatusCompleto();

int calcularBarras(int32_t rssi);
const char* avaliarQualidade(int32_t rssi);

void centralizarTexto(String texto, int linha);
