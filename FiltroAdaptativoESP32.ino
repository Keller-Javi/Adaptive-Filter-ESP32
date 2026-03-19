#include <driver/adc.h>
#include <driver/dac.h>

// Variables globales
int adc0Value = 0;  // Valor leído por ADC1_CH0 (GPIO36 - ruido)
int adc1Value = 0;  // Valor leído por ADC1_CH3 (GPIO39 - ruido + señal)

// Variables del filtro adaptativo
float w[10], x[10], e, y;
float mu = 0.1;

// Configuración del ADC
void setupADC() {
    adc1_config_width(ADC_WIDTH_BIT_12);  // Resolución de 12 bits

    // 0dB atenuación para rango 0-1.1V (al exceder este rango se recorta la señal)
    adc1_config_channel_atten(ADC1_CHANNEL_0, ADC_ATTEN_DB_0);  // GPIO36
    adc1_config_channel_atten(ADC1_CHANNEL_3, ADC_ATTEN_DB_0);  // GPIO39
}

// Configuración del DAC
void setupDAC() {
    dac_output_enable(DAC_CHANNEL_1);  // GPIO25 - señal filtrada
    dac_output_enable(DAC_CHANNEL_2);  // GPIO26 - señal original
}

void setup() {
    Serial.begin(115200);

    setupADC();
    setupDAC();

    // Inicializa coeficientes y muestras en 0
    for (int i = 0; i < 10; i++) {
        w[i] = 0.0;
        x[i] = 0.0;
    }

    pinMode(23, OUTPUT);
}

void loop() {
    
    // Lee señales del ADC
    adc0Value = adc1_get_raw(ADC1_CHANNEL_0);  // Ruido (GPIO36)
    adc1Value = adc1_get_raw(ADC1_CHANNEL_3);  // Señal + ruido (GPIO39)

    // Desplaza buffer de muestras
    for (int i = 0; i < 9; i++) {
        x[i] = x[i + 1];
    }

    // Nueva muestra de ruido normalizada a [-0.5, 0.5]
    x[9] = (adc0Value * 0.0002442f) - 0.5f;

    // Calcula salida del filtro FIR
    y = 0.0f;
    for (int i = 0; i < 10; i++) {
        y += w[i] * x[9 - i];
    }

    // Señal deseada (ADC1_CH3), también normalizada
    float d_n = (adc1Value * 0.0002442f) - 0.5f;

    // Calcula error
    e = d_n - y;

    // Actualiza coeficientes del filtro LMS
    digitalWrite(23,HIGH);
    for (int i = 0; i < 10; i++) {
        w[i] += 2.0f * mu * e * x[9 - i];
    }
    digitalWrite(23,LOW);

    // Calcula señal de salida para el DAC
    float output_signal = (e + 0.5f) * 255.0f;  // Re-escala a [0, 255] (debido a los 8 bits del DAC)
    output_signal = constrain(output_signal, 0, 255);

    uint8_t dac_input = adc1Value >> 4;  // Convierte la señal original leida en el ADC de 12 bits a 8 bits

    dac_output_voltage(DAC_CHANNEL_1, (uint8_t)output_signal);  // Señal filtrada
    dac_output_voltage(DAC_CHANNEL_2, dac_input);               // Señal original

    delayMicroseconds(667);  // Delay para cumplir con los 1500 Hz de muestreo
}
