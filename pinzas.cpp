#include <iostream>
#include <fstream>
using namespace std;

int main() {

    // arrays enunciado
    float datos[100][3];
    int ids[100];
    float galga[100];
    float fuerza_izq[100];
    float fuerza_der[100];

    int contador = 0; // numero muestras leidas

    // 1. abrir archivo
    ifstream archivo("datos_pinza.txt");
    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir el archivo datos_pinza.txt" << endl;
        return 1;
    }

    // 2. leer datos (limite 100 lineas)
    while (contador < 100 &&
           (archivo >> ids[contador] >> galga[contador] >> fuerza_izq[contador] >> fuerza_der[contador])) {

        // guardar en matriz
        datos[contador][0] = galga[contador];
        datos[contador][1] = fuerza_izq[contador];
        datos[contador][2] = fuerza_der[contador];

        contador++;
    }

    archivo.close();

    //3. confirmacion de lectura
    cout << "Se han leido " << contador << " muestras correctamente." << endl;

    //4. mostrar datos leidos
    cout << "\n--- Datos leidos ---\n";
    for (int i = 0; i < contador; i++) {
        cout << "ID: " << ids[i]
            << " | Galga: " << galga[i]
            << " | Fuerza izquerda: " << fuerza_izq[i]
            << " | Fuerza derecha: " << fuerza_der[i]
            << endl;
    }

    //5.  calcular medias 
    float suma_galga = 0;
    float suma_izq = 0;
    float suma_der = 0;

    for (int i = 0; i < contador; i++) {
        suma_galga += galga[i];
        suma_izq += fuerza_izq[i];
        suma_der += fuerza_der[i];
    }

    float media_galga = suma_galga / contador;
    float media_izq = suma_izq / contador;
    float media_der = suma_der / contador;

    cout << "\n--- Medias ---\n";
    cout << "Media galga: " << media_galga << endl;
    cout << "Media fuerza izquierda: " << media_izq << endl;
    cout << "Media fuerza derecha: " << media_der << endl;

   
    //6.  evaluar estabilidad 
    cout << "\n--- Estabilidad ---\n";

    for (int i = 0; i < contador; i++) {
        float diferencia = fuerza_izq[i] - fuerza_der[i];
        if (diferencia < 0) diferencia = -diferencia; // valor absoluto

        if (diferencia < 0.1) {
            cout << "ID " << ids[i] << " -> ESTABLE (dif = " << diferencia << ")\n";
        } else {
            cout << "ID " << ids[i] << " -> INESTABLE (dif = " << diferencia << ")\n";
        }
    }


    //7.  EXTRA: calcular valores maximos y minimos 
    float max_galga = galga[0], min_galga = galga[0];
    float max_izq = fuerza_izq[0], min_izq = fuerza_izq[0];
    float max_der = fuerza_der[0], min_der = fuerza_der[0];

    for (int i = 1; i < contador; i++) {
        if (galga[i] > max_galga) max_galga = galga[i];
        if (galga[i] < min_galga) min_galga = galga[i];

        if (fuerza_izq[i] > max_izq) max_izq = fuerza_izq[i];
        if (fuerza_izq[i] < min_izq) min_izq = fuerza_izq[i];

        if (fuerza_der[i] > max_der) max_der = fuerza_der[i];
        if (fuerza_der[i] < min_der) min_der = fuerza_der[i];
    }

    cout << "\n--- Valores maximos y minimos ---\n";
    cout << "Galga -> min: " << min_galga << " | max: " << max_galga << endl;
    cout << "Fuerza izquierda -> min: " << min_izq << " | max: " << max_izq << endl;
    cout << "Fuerza derecha -> min: " << min_der << " | max: " << max_der << endl;



    //8.  EXTRA: calcular fuerza total
    float fuerza_total[100];
    float suma_total = 0;

    for (int i = 0; i < contador; i++) {
        fuerza_total[i] = fuerza_izq[i] + fuerza_der[i];
        suma_total += fuerza_total[i];
    }

    float media_total = suma_total / contador;

    // Calcular max y min de fuerza total
    float max_total = fuerza_total[0];
    float min_total = fuerza_total[0];

    for (int i = 1; i < contador; i++) {
        if (fuerza_total[i] > max_total) max_total = fuerza_total[i];
        if (fuerza_total[i] < min_total) min_total = fuerza_total[i];
    }

    cout << "\n--- Fuerza total aplicada ---\n";
    cout << "Media fuerza total: " << media_total << endl;
    cout << "Fuerza total -> min: " << min_total << " | max: " << max_total << endl;



    //9.  generar archivo resultados
    ofstream salida("resultados_pinza.txt");

    if (!salida.is_open()) {
        cout << "Error: no se pudo crear el archivo resultados_pinza.txt" << endl;
        return 1;
    }

    salida << "RESULTADOS DEL ANALISIS DE LA PINZA\n\n";

    // medias 
    salida << "Medias:\n";
    salida << "Media galga: " << media_galga << "\n";
    salida << "Media fuerza izquierda: " << media_izq << "\n";
    salida << "Media fuerza derecha: " << media_der << "\n\n";

    // estabilidad 
    salida << "Estabilidad por muestra:\n";
    for (int i = 0; i < contador; i++) {
        float diferencia = fuerza_izq[i] - fuerza_der[i];
        if (diferencia < 0) diferencia = -diferencia;

        if (diferencia < 0.1) {
            salida << "ID " << ids[i] << " -> ESTABLE (dif = " << diferencia << ")\n";
        } else {
            salida << "ID " << ids[i] << " -> INESTABLE (dif = " << diferencia << ")\n";
        }
    }

    salida << "\n--- Valores maximos y minimos ---\n";
    salida << "Galga -> min: " << min_galga << " | max: " << max_galga << "\n";
    salida << "Fuerza izquierda -> min: " << min_izq << " | max: " << max_izq << "\n";
    salida << "Fuerza derecha -> min: " << min_der << " | max: " << max_der << "\n";

    salida << "\n--- Fuerza total aplicada ---\n";
    salida << "Media fuerza total: " << media_total << "\n";
    salida << "Fuerza total -> min: " << min_total << " | max: " << max_total << "\n";

    salida.close();

    cout << "\nArchivo 'resultados_pinza.txt' generado correctamente.\n";

    
    
    return 0;
}
