#include <WiFi.h>
#include "globals.h"
#include "config.h"
#include "display_manager.h"

bool verificarInternetViaTCP()
{
    WiFiClient client;

    bool conectado = client.connect("google.com", 80);

    client.stop();

    return conectado;
}

void gerenciarWiFi()
{
    static int ciclosSemInternet = 0;

    if (wifiApagando)
        return;

    if (tempoDeAguardarConexao &&
        (millis() - tempoInicioConexao >= tempoMaximoInicial))
    {
        tempoDeAguardarConexao = false;
    }

    if (!tempoDeAguardarConexao &&
        (WiFi.status() != WL_CONNECTED ||
         WiFi.localIP().toString() == "0.0.0.0" ||
         WiFi.RSSI() <= -90) &&
        modoConfig == ESPERANDO_COMANDO)
    {
        mostrarIndisponivel();
        delay(500);
    }

    if (WiFi.status() != WL_CONNECTED)
    {
        if (conectadoAnterior)
        {
            if (!primeiraConexao)
                contadorDesconexoes++;

            conectadoAnterior = false;

            Serial.println("[Wi-Fi] Desconexao detectada.");
        }

        if (!tentandoReconectar)
        {
            tentandoReconectar = true;
            ultimoTempoReconexao = millis();
        }
        else if (millis() - ultimoTempoReconexao >= intervaloReconexao)
        {
            Serial.println("[Wi-Fi] Tentando reconectar...");

            WiFi.disconnect(true);
            WiFi.begin(ssid.c_str(), senha.c_str());

            ultimoTempoReconexao = millis();
        }

        ciclosSemInternet = 0;
    }
    else
    {
        conectadoAnterior = true;
        tentandoReconectar = false;

        if (primeiraConexao)
            primeiraConexao = false;

        if (millis() - ultimoPing >= intervaloPing)
        {
            conectadoInternet = verificarInternetViaTCP();

            ultimoPing = millis();

            if (!conectadoInternet)
            {
                ciclosSemInternet++;

                if (ciclosSemInternet >= 2)
                {
                    WiFi.disconnect(true);
                    WiFi.begin(ssid.c_str(), senha.c_str());

                    ciclosSemInternet = 0;
                }
            }
            else
            {
                ciclosSemInternet = 0;
            }
        }
    }
}
