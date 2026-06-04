#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#include "globals.h"
#include "config.h"
#include "display_manager.h"

class CallbacksServidor : public BLEServerCallbacks
{
    void onConnect(BLEServer *pServer)
    {
        dispositivoConectado = true;
    }

    void onDisconnect(BLEServer *pServer)
    {
        dispositivoConectado = false;
    }
};

class CallbacksCaracteristica : public BLECharacteristicCallbacks
{
    void onWrite(BLECharacteristic *pCaracteristica)
    {
        bufferRecebido = pCaracteristica->getValue().c_str();
        bufferRecebido.trim();
    }
};

void iniciarBLE()
{
    BLEDevice::init("MONITOR_WIFI");

    servidorBLE = BLEDevice::createServer();
    servidorBLE->setCallbacks(new CallbacksServidor());

    BLEService *servico = servidorBLE->createService(UUID_SERVICO);

    caracteristicaTX = servico->createCharacteristic(
        UUID_CARACTERISTICA_TX,
        BLECharacteristic::PROPERTY_NOTIFY);

    caracteristicaTX->addDescriptor(new BLE2902());

    caracteristicaRX = servico->createCharacteristic(
        UUID_CARACTERISTICA_RX,
        BLECharacteristic::PROPERTY_WRITE);

    caracteristicaRX->setCallbacks(new CallbacksCaracteristica());

    servico->start();

    BLEAdvertising *anuncio = BLEDevice::getAdvertising();

    anuncio->addServiceUUID(UUID_SERVICO);
    anuncio->start();

    caracteristicaTX->setValue(
        "Digite CONFIGURAR WIFI ou APAGAR WIFI");

    telaBluetoothAtivo();
}

void processarBLE()
{
    if (modoConfig == ESPERANDO_COMANDO &&
        bufferRecebido.length() > 0)
    {
        if (bufferRecebido.equalsIgnoreCase("CONFIGURAR WIFI"))
        {
            modoConfig = ESPERANDO_SSID;

            bufferRecebido = "";
            novoSSID = "";
            novaSenha = "";

            caracteristicaTX->setValue("Informe o SSID:");

            telaConfigurarWiFi();
        }
        else if (bufferRecebido.equalsIgnoreCase("APAGAR WIFI"))
        {
            wifiApagando = true;

            prefs.begin("wifi", false);

            prefs.remove("ssid");
            prefs.remove("senha");

            prefs.end();

            ssid = "";
            senha = "";

            caracteristicaTX->setValue(
                "WIFI apagado! Reiniciando...");

            telaWiFiApagado();

            delay(5000);

            ESP.restart();
        }

        bufferRecebido = "";
    }
    else if (modoConfig == ESPERANDO_SSID &&
             bufferRecebido.length() > 0)
    {
        novoSSID = bufferRecebido;

        modoConfig = ESPERANDO_SENHA;

        bufferRecebido = "";

        caracteristicaTX->setValue("Informe a senha:");

        telaSSID_OK();
    }
    else if (modoConfig == ESPERANDO_SENHA &&
             bufferRecebido.length() > 0)
    {
        novaSenha = bufferRecebido;

        modoConfig = ESPERANDO_COMANDO;

        bufferRecebido = "";

        caracteristicaTX->setValue(
            "Credenciais salvas. Reiniciando...");

        telaSenha_OK();

        prefs.begin("wifi", false);

        prefs.putString("ssid", novoSSID);
        prefs.putString("senha", novaSenha);

        prefs.end();

        delay(2000);

        ESP.restart();
    }
}
