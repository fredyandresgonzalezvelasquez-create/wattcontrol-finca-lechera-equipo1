#pragma once

// --- Directivas del preprocesador ------------------------------------------
#define HORAS_DIA 24
#define DIAS_SEMANA 7
#define MAX_CARGAS 5
#define SEMILLA 2026

// --- Constantes del negocio: FINCA LECHERA ---------------------------------
const float POTENCIA_ENFRIADOR = 3.0;
const float POTENCIA_ORDENADORA = 3.0;
const float POTENCIA_BOMBA = 3.0;
const float POTENCIA_CONTRATADA = 7.5;
const float PRECIO_CARO = 800.0;
const float PRECIO_ESCASEZ = 1500.0;
const int PICO_INICIO = 18;
const int PICO_FIN = 20;
const float NIVEL_ALERTA_EMBALSES = 40.0;
const int HORAS_MIN_ORDENADORA = 6;
const int HORAS_MIN_BOMBA = 4;
const int FALLA_CADA = 20;

// --- Constantes del mercado y de la simulacion -----------------------------
const float NIVEL_EMBALSES_INICIAL = 46.0;
const float BAJADA_EMBALSES_HORA = 0.5;
const int HORA_MINIMA = 0;
const int HORA_MAXIMA = HORAS_DIA - 1;
const float PORCENTAJE_MINIMO = 0.0;
const float PORCENTAJE_MAXIMO = 100.0;
const float DURACION_HORA = 1.0;
const int HORA_EJEMPLO = 12;
const float PRECIO_EJEMPLO = 500.0;
const float EMBALSES_EJEMPLO = 60.0;

// --- EA3: semana real y validacion de textos --------------------------------
const int MIN_LETRAS = 3;
const int SEMANAS_MES = 4;
const char* const NOMBRE_DIA[DIAS_SEMANA] = {
    "Lun 21", "Mar 22", "Mie 23", "Jue 24", "Vie 25", "Sab 26", "Dom 27"
};
