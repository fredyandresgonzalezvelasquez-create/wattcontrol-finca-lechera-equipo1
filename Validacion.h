#pragma once
#include <string>
#include <cctype>
#include "configuracion.h"
using namespace std;

// Valida un texto (nombre del negocio o del responsable) con funciones de string:
// no vacio, minimo MIN_LETRAS letras y primera letra mayuscula.
// Si no es valido, deja en "motivo" la razon.
inline bool textoValido(string texto, string& motivo) {
    if (texto.empty()) {
        motivo = "no puede estar vacio";
        return false;
    }

    int letras = 0;
    for (size_t i = 0; i < texto.length(); i++) {
        if (isalpha((unsigned char)texto.at(i))) letras++;
    }
    if (texto.length() < (size_t)MIN_LETRAS || letras < MIN_LETRAS) {
        motivo = "debe tener minimo 3 letras";
        return false;
    }

    char primera = texto.at(0);
    if (primera < 'A' || primera > 'Z') {
        motivo = "la primera letra debe ser mayuscula (A-Z, sin tilde)";
        return false;
    }
    return true;
}
