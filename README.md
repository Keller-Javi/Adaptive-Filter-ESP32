# Cancelación Adaptativa de Ruido con ESP32 (Filtro LMS)

**Descripción breve:**  
Este proyecto implementa un sistema de **cancelación adaptativa de ruido** utilizando un **ESP32** y el algoritmo de **Mínimos Cuadrados Medios (LMS)**.
El sistema toma dos señales de entrada:
- Una señal de referencia de ruido
- Una señal contaminada (señal + ruido)
Luego filtra adaptativamente el ruido para recuperar la señal original en tiempo real.

## **Cómo Funciona**
El sistema utiliza un filtro FIR adaptativo entrenado con el algoritmo LMS:
1. La señal de referencia de ruido se muestrea y se almacena en un buffer
2. La salida del filtro se calcula como una suma ponderada
3. Se calcula la señal de error: e(n) = d(n) - y(n)
4. Se actualizan los coeficientes del filtro: w(n+1) = w(n) + 2μe(n)x(n)

Donde:
- d(n) es la señal con ruido
- y(n) es la salida del filtro
- e(n) es el error (señal filtrada)
- μ es la tasa de aprendizaje

## **Configuración de Hardware**
Entradas:
- GPIO36 (ADC1_CH0) → Señal de referencia de ruido
- GPIO39 (ADC1_CH3) → Señal + ruido

Salidas:
- GPIO25 (DAC1) → Señal filtrada
- GPIO26 (DAC2) → Señal original con ruido

Notas:
- Resolución del ADC: 12 bits
- Resolución del DAC: 8 bits
- Las señales de entrada deben estar dentro de ~0–1.1V (atenuación 0 dB)

## **Detalles de Muestreo**

- Frecuencia de muestreo: ~1500 Hz
- Controlada mediante delayMicroseconds(667)

## **Experimento realizado**
El sistema fue probado utilizando:
- Señal deseada: onda senoidal de baja frecuencia (~10 Hz)
- Ruido: señal senoidal de mayor frecuencia (entre ~150 Hz y 1500 Hz)

El ruido se suma a la señal mediante un circuito analógico, y el ESP32 se encarga de adaptarse dinámicamente para eliminarlo.

**Resultado**: Se logró recuperar la señal original con buena precisión, observándose en osciloscopio que la salida del filtro converge hacia una señal senoidal limpia luego de un período de adaptación.