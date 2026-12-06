#include <Wire.h>

// Endereço I2C do sintonizador Sony
#define SONY_TUNER_ADDR 0x61

// Variáveis para armazenar os bytes do prescaler
unsigned int h_freq;
unsigned int l_freq;

// Buffer para ler os 4 bytes de status do sintonizador
byte tunerRdBuf[4]; 

// Funo para enviar o comando I2C para a banda MW
void sendData_MW() {
    Wire.beginTransmission(SONY_TUNER_ADDR);
    Wire.write(0x80);
    Wire.write(h_freq);
    Wire.write(l_freq);
    Wire.write(0xB7);
    Wire.write(0x80);
    Wire.write(0x0A);
    Wire.write(0x40);
    Wire.write(0xA0);
    Wire.write(0x16);
    Wire.endTransmission();
}

// Funo para calcular e definir a frequncia para a banda MW
// Frequncia de entrada em kHz
void setFreq_MW(unsigned int freq_khz) {
    // A frmula : Prescaler = Frequncia (kHz) + Frequncia Intermediria (10700)
    unsigned int prescaler = freq_khz + 10700;

    // Divide o valor de 16 bits do prescaler em dois bytes
    h_freq = prescaler >> 8;
    l_freq = prescaler & 0xFF;

    // Envia o comando I2C com os novos valores
    sendData_MW();
}

void setup() {
    Wire.begin();
    Serial.begin(9600);
    Serial.println("Sintonizador MW pronto.");

    // Sintoniza uma estao de exemplo (ex: 750 kHz)
    setFreq_MW(7500);
    Serial.println("Tentando sintonizar 750 kHz...");
}

void loop() {
  printStatus();
  delay(500); // Aguarda um pouco antes de ler novamente
}

void printStatus() {
    unsigned int i = 0;
    Wire.requestFrom(SONY_TUNER_ADDR, 4);

    while (Wire.available() && i <= 4) {
        tunerRdBuf[i] = Wire.read();
        i++;
    }

    Serial.print("Status: ");
    for (int j = 0; j < i; j++) {
        Serial.print("0x");
        if (tunerRdBuf[j] < 0x10) {
            Serial.print("0");
        }
        Serial.print(tunerRdBuf[j], HEX);
        Serial.print(" ");
    }
    Serial.println();
}
