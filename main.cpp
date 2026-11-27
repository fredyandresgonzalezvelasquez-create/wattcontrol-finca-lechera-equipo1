// =============================================================
// WattControl - Gestor de energia de una FINCA LECHERA (El Nino 2026)
// EA3: matrices con precios reales, funciones, sobrecarga y string
// Negocio: finca lechera (ultimo digito del documento: 6)
// Autor: Fredy Andres Gonzalez Velasquez
// =============================================================
#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include "configuracion.h"
#include "Validacion.h"
#include "Mercado.h"
#include "CargaCritica.h"
#include "CargaAplazable.h"
#include "Negocio.h"

using namespace std;

// Pide un texto y lo repite hasta que sea valido (usa textoValido con funciones de string)
string pedirTexto(string etiqueta) {
    string texto, motivo;
    bool ok;
    do {
        cout << etiqueta;
        if (!getline(cin, texto)) exit(0);
        ok = textoValido(texto, motivo);
        if (!ok) cout << "  Dato invalido: " << motivo << "." << endl;
    } while (!ok);
    return texto;
}

void mostrarMenu(string negocio) {
    cout << endl << "===== WattControl: " << negocio << " =====" << endl;
    cout << "1. Ingresar lectura manual (hora, precio, embalses)" << endl;
    cout << "2. Evaluar decision de cada carga" << endl;
    cout << "3. Simular un dia de la semana real (hora por hora)" << endl;
    cout << "4. Simular la semana real (7 dias x 24 horas)" << endl;
    cout << "0. Salir" << endl;
    cout << "Opcion: ";
}

int pedirDia() {
    int dia;
    do {
        cout << "Dia (1 = " << NOMBRE_DIA[0] << " ... " << DIAS_SEMANA << " = " << NOMBRE_DIA[DIAS_SEMANA - 1] << "): ";
        cin >> dia;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); dia = 0; }
        if (dia < 1 || dia > DIAS_SEMANA) cout << "  Dia invalido." << endl;
    } while (dia < 1 || dia > DIAS_SEMANA);
    return dia - 1;
}

void leerLectura(int& hora, float& precio, float& embalses) {
    do {
        cout << "Hora (" << HORA_MINIMA << " a " << HORA_MAXIMA << "): ";
        cin >> hora;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); hora = HORA_MINIMA - 1; }
        if (hora < HORA_MINIMA || hora > HORA_MAXIMA) cout << "  Hora invalida." << endl;
    } while (hora < HORA_MINIMA || hora > HORA_MAXIMA);

    do {
        cout << "Precio de bolsa (COP/kWh): ";
        cin >> precio;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); precio = 0; }
        if (precio <= 0) cout << "  El precio debe ser mayor que 0." << endl;
    } while (precio <= 0);

    do {
        cout << "Nivel de los embalses (0 a 100 %): ";
        cin >> embalses;
        if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); embalses = PORCENTAJE_MINIMO - 1; }
        if (embalses < PORCENTAJE_MINIMO || embalses > PORCENTAJE_MAXIMO) cout << "  Nivel invalido." << endl;
    } while (embalses < PORCENTAJE_MINIMO || embalses > PORCENTAJE_MAXIMO);
    cout << "Lectura guardada." << endl;
}

int main() {
    srand(SEMILLA);

    string nombreNegocio = pedirTexto("Nombre del negocio: ");
    string responsable = pedirTexto("Nombre del responsable: ");

    Mercado mercado;
    CargaCritica enfriador("Enfriador", POTENCIA_ENFRIADOR);
    CargaAplazable ordenadora("Ordenadora", POTENCIA_ORDENADORA, HORAS_MIN_ORDENADORA);
    CargaAplazable bomba("Bomba", POTENCIA_BOMBA, HORAS_MIN_BOMBA);

    Negocio negocio(nombreNegocio, responsable, &mercado);
    negocio.agregarCarga(&enfriador);
    negocio.agregarCarga(&ordenadora);
    negocio.agregarCarga(&bomba);
    negocio.mostrar();
    if (!mercado.hayPrecios()) {
        cout << "AVISO: la matriz PRECIOS esta vacia. Pegue los precios del Anexo B en PreciosXM.h." << endl;
    }

    int hora = HORA_EJEMPLO;
    float precio = PRECIO_EJEMPLO, embalses = EMBALSES_EJEMPLO;
    int opcion;

    do {
        mostrarMenu(negocio.getNombre());
        cin >> opcion;
        if (cin.fail()) {
            cin.clear();
            opcion = -1;
        }

        switch (opcion) {
        case 1: leerLectura(hora, precio, embalses); break;
        case 2:
            cout << fixed << setprecision(1);
            cout << "Hora " << hora << " | precio " << precio << " | embalses " << embalses << " %" << endl;
            negocio.evaluar(hora, precio, embalses);
            break;
        case 3: negocio.simularDia(pedirDia()); break;
        case 4:
            negocio.simularSemana();
            cout << fixed << setprecision(0) << "Costo de la semana con gestor: $" << negocio.costoSemana()
                 << " | sin gestor: $" << negocio.costoSemanaSin() << endl;
            break;
        case 0: cout << "Hasta luego." << endl; break;
        default: cout << "Opcion invalida." << endl;
        }

        if (opcion != 0) {
            cout << endl << "Presione Enter para continuar...";
            cin.ignore(1000, '\n');
            cin.get();
        }
    } while (opcion != 0);

    return 0;
}
