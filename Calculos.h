#pragma once
#include "configuracion.h"

// FUNCION SOBRECARGADA: el mismo nombre "costo" con parametros distintos.

// Costo de UNA hora: potencia (kW) x duracion x precio (COP/kWh)
inline float costo(float kW, float precio) {
    return kW * DURACION_HORA * precio;
}

// Costo de VARIAS horas: suma los n costos del arreglo
inline float costo(float costos[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++) total = total + costos[i];
    return total;
}

// Promedio de los n valores de un arreglo
inline float promedio(float valores[], int n) {
    if (n <= 0) return 0;
    return costo(valores, n) / n;
}
