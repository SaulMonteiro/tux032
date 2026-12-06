#include <Wire.h>

// Endere�o I2C do sintonizador Sony
#define SONY_TUNER_ADDR 0x61

// Vari�veis para armazenar os bytes do prescaler
unsigned int h_freq;
unsigned int l_freq;

// Buffer para ler os 4 bytes de status do sintonizador
byte tunerRdBuf[4]; 

// Fun��o para enviar o comando I2C para a banda FM
void sendData_FM() {
    Wire.beginTransmission(SONY_TUNER_ADDR);
    Wire.write(0x80);
    Wire.write(h_freq);
    Wire.write(l_freq);
    Wire.write(0x64);
    Wire.write(0xB1);
    Wire.write(0xC6);
    Wire.write(0x4B);
    Wire.write(0xA2);
    Wire.write(0xD2);
    Wire.endTransmission();
}

// Fun��o para calcular e definir a frequ�ncia para a banda FM
// Frequ�ncia de entrada em kHz
void setFreq_FM(unsigned int freq_khz) {
    // A f�rmula �: Prescaler = (Frequ�ncia em kHz / 5) + 214
    unsigned int prescaler = (freq_khz / 5) + 214;

    // Divide o valor de 16 bits do prescaler em dois bytes
    h_freq = prescaler >> 8;
    l_freq = prescaler & 0xFF;

    // Envia o comando I2C com os novos valores
    sendData_FM();
}

void setup() {
    Wire.begin();
    Serial.begin(9600);
    Serial.println("Sintonizador FM pronto.");

    // Sintoniza uma estacao de exemplo (ex: 98.1 MHz = 98100 kHz)
    setFreq_FM(10155);
    Serial.println("Tentando sintonizar 98.1 MHz...");
}

void loop() {
  printStatus();
  delay(500); // Aguarda um pouco antes de ler novamente
}

void printStatus() {
    unsigned int i = 0;
    Wire.requestFrom(SONY_TUNER_ADDR, 4);

    while (Wire.available() && i < 4) {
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
