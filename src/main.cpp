#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "config.h"
#include "globals.h"
#include "display_manager.h"
#include "wifi_manager.h"
#include "ble_manager.h"

void setup()
{
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    Serial.begin(115200);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS))
    {
        Serial.println("[ERRO] Display OLED nao encontrado!");

        for (;;)
        {
        }
    }

    delay(100);

    display.clearDisplay();

    telaDeBoot();

    iniciarBLE();

    prefs.begin("wifi", true);

    ssid = prefs.getString("ssid", "");
    senha = prefs.getString("senha", "");

    prefs.end();

    if (ssid == "" || senha == "")
    {
        ssid = SSID_DEFAULT;
        senha = SENHA_DEFAULT;
    }

    if (ssid != "" && senha != "")
    {
        WiFi.begin(ssid.c_str(), senha.c_str());

        tempoInicioConexao = millis();

        tempoDeAguardarConexao = true;
    }
}

void loop()
{
    gerenciarWiFi();

    processarBLE();

    static int telaAtual = 0;

    unsigned long tempoAtual = millis();

    if (modoConfig == ESPERANDO_COMANDO)
    {
        if (WiFi.status() == WL_CONNECTED)
        {
            if (tempoAtual - ultimoTempoTroca >= intervaloTroca)
            {
                telaAtual = (telaAtual + 1) % 2;

                ultimoTempoTroca = tempoAtual;
            }

            if (telaAtual == 0)
            {
                mostrarStatusCompleto();
            }
            else
            {
                mostrarStatusSinal();
            }
        }
        else
        {
            mostrarIndisponivel();
        }
    }

    delay(100);
}
