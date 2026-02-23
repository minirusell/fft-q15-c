# fft-q15-c
# FFT Implementation in C (Q15 Fixed-Point)

Proyecto académico en C que implementa una **Fast Fourier Transform (FFT)** para una señal real utilizando representación en **punto fijo Q15**.

El objetivo es comprender el funcionamiento interno del algoritmo FFT y su implementación en entornos con recursos limitados (DSP / microcontroladores).

---

## Qué hace el proyecto

- Genera una señal de entrada real
- Convierte los datos de `float` a formato Q15
- Calcula los factores de giro (twiddle factors)
- Ejecuta la FFT manualmente
- Reconstruye el espectro complejo
- Convierte el resultado nuevamente a `float`
- Muestra los valores transformados por pantalla

---

## Objetivo del proyecto

Este proyecto está orientado a practicar:

- Implementación de la FFT desde cero
- Procesamiento digital de señales (DSP)
- Aritmética en punto fijo (Q15)
- Reordenamiento bit-reversal
- Operaciones complejas en C
- Comprensión del algoritmo Cooley-Tukey

---

## Conceptos trabajados

- Transformada Rápida de Fourier (FFT)
- Señales reales
- Factores de giro (twiddle factors)
- Mariposas (butterfly operations)
- Representación en punto fijo
- Conversión float ↔ Q15
- Eficiencia en sistemas embebidos

---
## Autor

Proyecto realizado por **Marcos** como práctica universitaria.

