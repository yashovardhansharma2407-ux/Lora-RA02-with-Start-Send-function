#include <SPI.h>
#include <LoRa.h>

#define SS    5
#define RST   14
#define DIO0  2

void setup()
{
    Serial.begin(115200);

    SPI.begin(18, 19, 23, 5);

    LoRa.setPins(SS, RST, DIO0);

    if (!LoRa.begin(433E6))
    {
        Serial.println("LoRa init failed");
        while (1);
    }

    LoRa.setSpreadingFactor(7);
    LoRa.setSignalBandwidth(125E3);
    LoRa.setCodingRate4(5);
    LoRa.enableCrc();
    LoRa.setSyncWord(0x12);

    LoRa.receive();

    Serial.println("GROUND READY");
}

void loop()
{
    receiveData();
    sendCommands();
}

void receiveData()
{
    int packetSize = LoRa.parsePacket();
    if (!packetSize) return;

    byte buffer[255];
    int i = 0;

    while (LoRa.available())
        buffer[i++] = LoRa.read();

    Serial.println("----- PACKET -----");
    Serial.print("Size: ");
    Serial.println(i);

    // TELEMETRY PACKET
    if (buffer[0] == 0xAA && buffer[1] == 0x55)
    {
        uint16_t id = (buffer[2] << 8) | buffer[3];

        Serial.println("TELEMETRY");
        Serial.print("ID: ");
        Serial.println(id);
    }
    else
    {
        Serial.println("STATUS");
        Serial.write(buffer, i);
        Serial.println();
    }

    Serial.print("RSSI: ");
    Serial.println(LoRa.packetRssi());

    Serial.print("SNR: ");
    Serial.println(LoRa.packetSnr());
    Serial.println();
}

void sendCommands()
{
    if (Serial.available())
    {
        String cmd = Serial.readStringUntil('\n');
        cmd.trim();
        cmd.toUpperCase();

        LoRa.beginPacket();
        LoRa.print(cmd);
        LoRa.endPacket();
        LoRa.receive();

        Serial.print("Sent: ");
        Serial.println(cmd);
    }
}