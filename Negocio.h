#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include "configuracion.h"
#include "Calculos.h"
#include "Medidor.h"
#include "Carga.h"
#include "Mercado.h"

using namespace std;

// Negocio: une todo y simula el dia y la semana real
class Negocio {
private:
    string nombre;
    string responsable;
    Medidor medidor;
    Carga* cargas[MAX_CARGAS];
    int numCargas;
    Mercado* mercado;

    float costos[DIAS_SEMANA][HORAS_DIA];      // costo CON gestor de cada hora
    float costosSin[DIAS_SEMANA][HORAS_DIA];   // costo SIN gestor de cada hora
    int diasCumplidos[MAX_CARGAS];             // dias en que cada carga cumplio sus horas minimas
    bool racionDia[DIAS_SEMANA];
    int horaRacion[DIAS_SEMANA];
    int fallas, recortes;
    bool semanaLista;

    float potenciaDecidida(bool decision[]) {
        float total = 0;
        for (int i = 0; i < numCargas; i++) {
            if (decision[i]) total = total + cargas[i]->getPotencia();
        }
        return total;
    }

    int aplicarReglaPotencia(bool decision[]) {
        int apagada = -1;
        if (potenciaDecidida(decision) > POTENCIA_CONTRATADA) {
            for (int i = 0; i < numCargas; i++) {
                if (decision[i] && !cargas[i]->esCritica()) {
                    bool esMejorCandidata = apagada == -1
                        || cargas[i]->getPotencia() > cargas[apagada]->getPotencia()
                        || (cargas[i]->getPotencia() == cargas[apagada]->getPotencia()
                            && cargas[i]->getHorasUso() > cargas[apagada]->getHorasUso());
                    if (esMejorCandidata) apagada = i;
                }
            }
            if (apagada != -1) decision[apagada] = false;
        }
        return apagada;
    }

    float ejecutarHora(bool decision[], float precio) {
        float costoHora = 0;
        for (int i = 0; i < numCargas; i++) {
            if (decision[i]) {
                cargas[i]->encender();
                medidor.acumular(cargas[i]->getPotencia(), precio);
                costoHora = costoHora + costo(cargas[i]->getPotencia(), precio);
            } else {
                cargas[i]->apagar();
            }
        }
        return costoHora;
    }

    void avisarRecorte(bool decisionAntes[], int apagada) {
        streamsize anterior = cout.precision(1);
        cout << "      ALERTA: la potencia (" << potenciaDecidida(decisionAntes) << " kW) supera la contratada ("
             << POTENCIA_CONTRATADA << " kW): se apaga " << cargas[apagada]->getNombre() << endl;
        cout.precision(anterior);
    }

    // Deja el dia listo: cargas en cero y costos del dia en cero
    void iniciarDia(int dia) {
        for (int i = 0; i < numCargas; i++) cargas[i]->reiniciar();
        for (int h = 0; h < HORAS_DIA; h++) {
            costos[dia][h] = 0;
            costosSin[dia][h] = 0;
        }
        racionDia[dia] = false;
        horaRacion[dia] = -1;
    }

    // Aplica las reglas de la Evidencia 2 a UNA hora (polimorfismo: debeEncender de cada carga).
    // Guarda el costo en las matrices. Si hay racionamiento, solo funciona la carga critica
    // (regla 2) y el dia continua.
    void procesarHora(int dia, int h, bool mostrar) {
        float precio = mercado->precio(dia, h);
        float embalses = mercado->nivelEmbalses(h);
        bool racion = precio > PRECIO_ESCASEZ && embalses < NIVEL_ALERTA_EMBALSES;

        float potenciaTotal = 0;
        for (int i = 0; i < numCargas; i++) potenciaTotal = potenciaTotal + cargas[i]->getPotencia();
        costosSin[dia][h] = costo(potenciaTotal, precio);

        bool decision[MAX_CARGAS];
        bool antes[MAX_CARGAS];
        int apagada = -1;
        bool falla = !racion && (rand() % FALLA_CADA == 0);

        if (racion || falla) {
            for (int i = 0; i < numCargas; i++) decision[i] = cargas[i]->esCritica();
            if (racion) {
                if (!racionDia[dia]) horaRacion[dia] = h;
                racionDia[dia] = true;
            } else {
                fallas++;
            }
        } else {
            for (int i = 0; i < numCargas; i++) decision[i] = cargas[i]->debeEncender(h, precio, embalses);
            for (int i = 0; i < numCargas; i++) antes[i] = decision[i];
            apagada = aplicarReglaPotencia(decision);
            if (apagada != -1) recortes++;
        }

        costos[dia][h] = ejecutarHora(decision, precio);

        if (mostrar) {
            cout << fixed << setprecision(0) << setw(5) << h;
            if (falla) cout << setw(8) << "--";
            else cout << setw(8) << precio;
            cout << setprecision(1) << setw(10) << embalses << setprecision(0);
            for (int i = 0; i < numCargas; i++) cout << setw(12) << (cargas[i]->estaEncendida() ? "ON" : "off");
            cout << setw(10) << costos[dia][h];
            if (racion) cout << "  RACIONAMIENTO: solo la critica";
            if (falla) cout << "  falla de lectura: solo la critica";
            cout << endl;
            if (apagada != -1) avisarRecorte(antes, apagada);
        }
    }

    void encabezadoHoras() {
        cout << setw(5) << "Hora" << setw(8) << "Precio" << setw(10) << "Embalses";
        for (int i = 0; i < numCargas; i++) cout << setw(12) << cargas[i]->getNombre();
        cout << setw(10) << "Costo" << endl;
    }

public:
    Negocio(string n, string r, Mercado* m) {
        nombre = n;
        responsable = r;
        mercado = m;
        numCargas = 0;
        fallas = 0;
        recortes = 0;
        semanaLista = false;
        for (int i = 0; i < MAX_CARGAS; i++) diasCumplidos[i] = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            racionDia[d] = false;
            horaRacion[d] = -1;
            for (int h = 0; h < HORAS_DIA; h++) {
                costos[d][h] = 0;
                costosSin[d][h] = 0;
            }
        }
    }

    void agregarCarga(Carga* c) {
        if (numCargas < MAX_CARGAS) {
            cargas[numCargas] = c;
            numCargas++;
        }
    }

    string getNombre() { return nombre; }
    string getResponsable() { return responsable; }

    void mostrar() {
        cout << fixed << setprecision(1);
        cout << "Negocio: " << nombre << " | responsable: " << responsable
             << " | potencia contratada " << POTENCIA_CONTRATADA << " kW" << endl;
        for (int i = 0; i < numCargas; i++) {
            cout << "  " << cargas[i]->getNombre() << " (" << cargas[i]->getPotencia() << " kW)"
                 << (cargas[i]->esCritica() ? " - critica" : " - aplazable") << endl;
        }
    }

    void evaluar(int hora, float precio, float embalses) {
        bool decision[MAX_CARGAS];
        for (int i = 0; i < numCargas; i++) {
            decision[i] = cargas[i]->debeEncender(hora, precio, embalses);
        }
        bool antes[MAX_CARGAS];
        for (int i = 0; i < numCargas; i++) antes[i] = decision[i];
        int apagada = aplicarReglaPotencia(decision);

        for (int i = 0; i < numCargas; i++) {
            cout << "  " << setw(12) << left << cargas[i]->getNombre() << right;
            if (decision[i]) cout << "ENCENDER" << endl;
            else if (i == apagada) cout << "APAGAR (supera la potencia contratada)" << endl;
            else cout << "APLAZAR (espera una hora mejor)" << endl;
        }
        if (apagada != -1) avisarRecorte(antes, apagada);
        cout << "  Potencia encendida: " << potenciaDecidida(decision) << " kW de "
             << POTENCIA_CONTRATADA << " kW contratados" << endl;
    }

    // ---------------- Funciones propias (con parametros y valor de retorno) ----------------

    // Costo CON gestor de un dia: usa la funcion sobrecargada costo(arreglo, n)
    float costoDia(int dia) { return costo(costos[dia], HORAS_DIA); }

    // Costo SIN gestor de un dia
    float costoSinDia(int dia) { return costo(costosSin[dia], HORAS_DIA); }

    // Costo CON gestor de toda la semana
    float costoSemana() {
        float total = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) total = total + costoDia(d);
        return total;
    }

    // Costo SIN gestor de toda la semana
    float costoSemanaSin() {
        float total = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) total = total + costoSinDia(d);
        return total;
    }

    // Indice (0 a 6) del dia con mayor costo con gestor
    int diaMasCaro() {
        int mayor = 0;
        for (int d = 1; d < DIAS_SEMANA; d++) {
            if (costoDia(d) > costoDia(mayor)) mayor = d;
        }
        return mayor;
    }

    // Hora mas cara de la semana: devuelve su costo y deja el dia y la hora en los parametros
    float horaMasCara(int& dia, int& hora) {
        dia = 0;
        hora = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            for (int h = 0; h < HORAS_DIA; h++) {
                if (costos[d][h] > costos[dia][hora]) {
                    dia = d;
                    hora = h;
                }
            }
        }
        return costos[dia][hora];
    }

    // ---------------- Simulaciones ----------------

    // Simula UN dia de la semana real (0 a 6) y muestra la tabla hora por hora
    void simularDia(int dia) {
        iniciarDia(dia);
        cout << "Dia: " << NOMBRE_DIA[dia] << " de septiembre de 2026" << endl;
        encabezadoHoras();
        for (int h = HORA_MINIMA; h <= HORA_MAXIMA; h++) {
            procesarHora(dia, h, true);
        }
        cout << fixed << setprecision(0);
        cout << "Costo del dia con gestor: $" << costoDia(dia)
             << " | sin gestor: $" << costoSinDia(dia) << endl;
        cout << "Para el reporte semanal use la opcion de simular la semana completa." << endl;
    }

    // Simula la semana real completa: 7 dias x 24 horas con dos for anidados
    void simularSemana() {
        medidor.reiniciar();
        fallas = 0;
        recortes = 0;
        for (int i = 0; i < numCargas; i++) diasCumplidos[i] = 0;

        for (int d = 0; d < DIAS_SEMANA; d++) {
            iniciarDia(d);
            for (int h = HORA_MINIMA; h <= HORA_MAXIMA; h++) {
                procesarHora(d, h, false);
            }
            for (int i = 0; i < numCargas; i++) {
                if (cargas[i]->cumpleMinimo()) diasCumplidos[i]++;
            }
        }
        semanaLista = true;
        cout << "Semana simulada (7 dias x 24 horas). Vea el reporte semanal." << endl;
    }

    // ---------------- Reporte semanal ----------------

    void reporteSemanal() {
        if (!semanaLista) {
            cout << "Primero simule la semana real." << endl;
            return;
        }
        cout << fixed << setprecision(0);
        cout << endl << "=== REPORTE SEMANAL: " << nombre << " (responsable: " << responsable << ") ===" << endl;
        cout << "Semana del 21 al 27 de septiembre de 2026" << endl << endl;
        cout << left << setw(10) << "Dia" << right << setw(16) << "Con gestor"
             << setw(16) << "Sin gestor" << setw(14) << "Ahorro" << endl;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            cout << left << setw(10) << NOMBRE_DIA[d] << right
                 << setw(15) << costoDia(d) << "$" << setw(15) << costoSinDia(d) << "$"
                 << setw(13) << costoSinDia(d) - costoDia(d) << "$" << endl;
        }

        float conGestor = costoSemana();
        float sinGestor = costoSemanaSin();
        float ahorro = sinGestor - conGestor;

        cout << left << setw(10) << "SEMANA" << right
             << setw(15) << conGestor << "$" << setw(15) << sinGestor << "$"
             << setw(13) << ahorro << "$" << endl << endl;

        int dMax = diaMasCaro();
        int dH, hH;
        float cH = horaMasCara(dH, hH);
        cout << "Dia mas caro:  " << NOMBRE_DIA[dMax] << " ($" << costoDia(dMax) << ")" << endl;
        cout << "Hora mas cara: " << NOMBRE_DIA[dH] << " a las " << hH << ":00 ($" << cH
             << ", precio de bolsa $" << mercado->precio(dH, hH) << "/kWh)" << endl;
        int dP, hP;
        float pP = mercado->precioMaximo(dP, hP);
        if (dP != dH || hP != hH) {
            cout << "Hora de mayor precio de bolsa: " << NOMBRE_DIA[dP] << " a las " << hP << ":00 ($" << pP
                 << "/kWh); con gestor ese dia-hora cuesta $" << costos[dP][hP] << endl;
        }
        cout << "Energia consumida con gestor (medidor): " << setprecision(1) << medidor.getKWh() << " kWh" << setprecision(0) << endl;
        float porDia[DIAS_SEMANA];
        for (int d = 0; d < DIAS_SEMANA; d++) porDia[d] = costoDia(d);
        cout << "Costo promedio por dia (con gestor): $" << promedio(porDia, DIAS_SEMANA) << endl;
        cout << "Costo con gestor:  $" << conGestor << endl;
        cout << "Costo sin gestor:  $" << sinGestor << endl;
        cout << "Ahorro semanal:    $" << ahorro;
        if (sinGestor > 0) cout << " (" << setprecision(1) << ahorro / sinGestor * 100 << " %)" << setprecision(0);
        cout << endl;
        cout << "Ahorro mensual proyectado (x " << SEMANAS_MES << "): $" << ahorro * SEMANAS_MES << endl << endl;

        cout << "Horas minimas de las cargas aplazables:" << endl;
        for (int i = 0; i < numCargas; i++) {
            if (!cargas[i]->esCritica()) {
                cout << "  " << setw(12) << left << cargas[i]->getNombre() << right
                     << "cumplio sus " << cargas[i]->getHorasMinimas() << " h minimas en "
                     << diasCumplidos[i] << " de " << DIAS_SEMANA << " dias" << endl;
            }
        }

        int diasRacion = 0;
        for (int d = 0; d < DIAS_SEMANA; d++) {
            if (racionDia[d]) {
                diasRacion++;
                cout << "  ALERTA: racionamiento el " << NOMBRE_DIA[d] << " desde las " << horaRacion[d]
                     << ":00 (solo funciono la carga critica)" << endl;
            }
        }
        cout << "Fallas de lectura: " << fallas << " | recortes por potencia: " << recortes
             << " | dias con racionamiento: " << diasRacion << endl;
    }
};
