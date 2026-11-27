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

public:
    Negocio(string n, string r, Mercado* m) {
        nombre = n;
        responsable = r;
        mercado = m;
        numCargas = 0;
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
};
