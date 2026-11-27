#pragma once
#include "configuracion.h"
#include "PreciosXM.h"

// Mercado: da el precio real de cada dia y hora y el nivel de los embalses (ASOCIACION)
class Mercado {
private:
    float PRECIOS[DIAS_SEMANA][HORAS_DIA];   // fila = dia, columna = hora

public:
    Mercado() {
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                PRECIOS[d][h] = PRECIOS_XM[d][h];
            }
        }
    }

    // Precio real de un dia (0 a 6) y una hora (0 a 23); reemplaza al rand()
    float precio(int dia, int hora) {
        if (dia < 0 || dia >= DIAS_SEMANA || hora < HORA_MINIMA || hora > HORA_MAXIMA) return 0;
        return PRECIOS[dia][hora];
    }

    // Dice si ya se pegaron los datos del Anexo B (al menos un precio mayor que 0)
    bool hayPrecios() {
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                if (PRECIOS[d][h] > 0) return true;
            }
        }
        return false;
    }

    // Precio de bolsa mas alto de la semana; deja su dia y su hora en los parametros
    float precioMaximo(int& dia, int& hora) {
        dia = 0;
        hora = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                if (PRECIOS[d][h] > PRECIOS[dia][hora]) {
                    dia = d;
                    hora = h;
                }
            }
        }
        return PRECIOS[dia][hora];
    }

    float nivelEmbalses(int hora) {
        float nivel = NIVEL_EMBALSES_INICIAL - hora * BAJADA_EMBALSES_HORA;
        if (nivel < PORCENTAJE_MINIMO) nivel = PORCENTAJE_MINIMO;
        return nivel;
    }
};
