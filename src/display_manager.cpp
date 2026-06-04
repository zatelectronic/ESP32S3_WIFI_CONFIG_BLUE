#include <Arduino.h>
#include <WiFi.h>
#include "globals.h"

void centralizarTexto(String texto, int linha)
{
    int larguraTexto = texto.length() * 6;
    int x = (128 - larguraTexto) / 2;
    display.setCursor(x, linha);
    display.println(texto);
}

void telaDeBoot()
{
    display.clearDisplay();
    delay(50);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    centralizarTexto("INICIALIZANDO...", (64 - 8) / 2);
    display.display();
    delay(2000);
}

void mostrarIndisponivel()
{
    static bool alterna = false;
    static unsigned long ultimoToggle = 0;

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.fillRect(0, 0, 128, 64, SSD1306_BLACK);

    centralizarTexto("WIFI OFF", 12);

    if (millis() - ultimoToggle >= 1000)
    {
        alterna = !alterna;
        ultimoToggle = millis();
    }

    if (alterna)
    {
        centralizarTexto("DESCONECTADO!", 32);
    }
    else
    {
        centralizarTexto("BUSCANDO...", 32);
    }

    display.display();
}

void telaConfigurarWiFi()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("CONFIGURAR WIFI", 16);
    centralizarTexto("Envie SSID:", 32);

    display.display();
}

void telaSSID_OK()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("SSID OK", 16);
    centralizarTexto("Envie SENHA:", 32);

    display.display();
}

void telaSenha_OK()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("Senha OK", 16);
    centralizarTexto("Salvando...", 32);

    display.display();
}

void telaWiFiApagado()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("Wi-Fi apagado", 16);
    centralizarTexto("Reiniciando...", 32);

    display.display();
}

void telaBluetoothAtivo()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("BLUETOOTH ATIVO *_*", 24);

    display.display();
}

int calcularBarras(int32_t rssi)
{
    if (rssi >= -50) return 10;
    if (rssi >= -60) return 8;
    if (rssi >= -70) return 6;
    if (rssi >= -80) return 4;
    if (rssi >= -90) return 2;
    return 1;
}

const char* avaliarQualidade(int32_t rssi)
{
    if (rssi >= -50) return "EXCELENTE";
    if (rssi >= -60) return "MUITO BOM";
    if (rssi >= -70) return "BOM";
    if (rssi >= -80) return "REGULAR";
    if (rssi >= -90) return "FRACO";

    return "PESSIMO";
}

void mostrarStatusSinal()
{
    display.clearDisplay();
    display.setTextSize(1);

    int32_t rssi = WiFi.RSSI();

    const char* qualidade = avaliarQualidade(rssi);

    centralizarTexto("SINAL: " + String(qualidade), 4);

    int barras = calcularBarras(rssi);

    int larguraTotal = 10 * 9;
    int xBase = (128 - larguraTotal) / 2;
    int yBase = 22;
    int larguraBarra = 8;
    int alturaMax = 24;

    for (int i = 0; i < 10; i++)
    {
        int altura = (i < barras) ? alturaMax : 5;

        display.fillRect(
            xBase + i * 9,
            yBase + (alturaMax - altura),
            larguraBarra,
            altura,
            SSD1306_WHITE);
    }

    centralizarTexto("DESCONEXOES: " + String(contadorDesconexoes), 55);

    display.display();
}

void mostrarStatusCompleto()
{
    display.clearDisplay();
    display.setTextSize(1);

    centralizarTexto("WIFI: " + ssid.substring(0, 16), 10);

    centralizarTexto(
        "IP: " + WiFi.localIP().toString().substring(0, 16),
        25);

    centralizarTexto(
        "INTERNET: " + String(conectadoInternet ? "ONLINE" : "OFFLINE"),
        40);

    display.display();
}
