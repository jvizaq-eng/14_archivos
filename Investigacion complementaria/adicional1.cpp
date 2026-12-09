#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

class Postulante {
private:
    string codigo;
    string nombresApellidos;
    int puntajes[4];
    int puntajeTotal;
public:
    Postulante() {
        codigo = "";
        nombresApellidos = "";
        for (int i = 0; i < 4; i++) {
            puntajes[i] = 0;
        }
        puntajeTotal = 0;
    }

    void registrarDatos() {
        cout << "Codigo del postulante: ";
        cin >> codigo;
        cout << "Nombres y apellidos: ";
        getline(cin >> ws, nombresApellidos);

        puntajeTotal = 0;
        for (int i = 0; i < 4; i++) {
            do {
                cout << "Puntaje componente " << (i + 1) << " (1-25): ";
                cin >> puntajes[i];
                if (puntajes[i] < 1 || puntajes[i] > 25) {
                    cout << "Error: El puntaje debe estar entre 1 y 25.\n";
                }
            } while (puntajes[i] < 1 || puntajes[i] > 25);
            puntajeTotal += puntajes[i];
        }
    }

    void cargarDatos(string cod, string nom, int p1, int p2, int p3, int p4, int total) {
        codigo = cod;
        nombresApellidos = nom;
        puntajes[0] = p1;
        puntajes[1] = p2;
        puntajes[2] = p3;
        puntajes[3] = p4;
        puntajeTotal = total;
    }

    void guardarEnArchivo(ofstream &archivo) {
        archivo << codigo << ";" << nombresApellidos << ";" << puntajes[0] << ";" << puntajes[1] << ";" << puntajes[2] << ";" << puntajes[3] << ";" << puntajeTotal << endl;
    }
    int getPuntajeTotal() {
        return puntajeTotal;
    }

    void mostrarDatos() {
        cout << "Codigo: " << codigo << endl;
        cout << "Nombres y apellidos: " << nombresApellidos << endl;
        cout << "Componentes: " << puntajes[0] << ", " << puntajes[1] 
             << ", " << puntajes[2] << ", " << puntajes[3] << endl;
        cout << "Puntaje total: " << puntajeTotal << " / 100" << endl;
    }
};

void registrarPostulantes(int n) {
    ofstream archivo("postulantes.txt", ios::out);
    if (!archivo) {
        cout << "Error al crear el archivo postulantes.txt." << endl;
        return;
    }

    Postulante p;
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Postulante " << i << " ---\n";
        p.registrarDatos();
        p.guardarEnArchivo(archivo);
    }

    archivo.close();
    cout << "\nRegistros guardados correctamente en postulantes.txt.\n";
}

void mostrarMejorPostulante() {
    ifstream archivo("postulantes.txt");
    if (!archivo) {
        cout << "Error al abrir el archivo postulantes.txt." << endl;
        return;
    }

    string linea, cod, nom, t1, t2, t3, t4, tTotal;
    Postulante actual, mejor;
    int maxPuntaje = -1;

    while (getline(archivo, linea)) {
        stringstream registro(linea);

        if (getline(registro, cod, ';') && getline(registro, nom, ';') && getline(registro, t1, ';') && getline(registro, t2, ';') && getline(registro, t3, ';') && getline(registro, t4, ';') && getline(registro, tTotal)) {
            actual.cargarDatos(cod, nom, stoi(t1), stoi(t2), stoi(t3), stoi(t4), stoi(tTotal));
            if (actual.getPuntajeTotal() > maxPuntaje) {
                maxPuntaje = actual.getPuntajeTotal();
                mejor = actual;
            }
        }
    }
    archivo.close();

    if (maxPuntaje != -1) {
        cout << "\n===== POSTULANTE CON MAYOR PUNTAJE =====\n";
        mejor.mostrarDatos();
    } else {
        cout << "\nNo hay registros en el archivo.\n";
    }
}

int main() {
    int n;
    cout << "Ingrese la cantidad de postulantes a registrar: ";
    cin >> n;

    if (n > 0) {
        registrarPostulantes(n);
        mostrarMejorPostulante();
    } else {
        cout << "Cantidad invalida." << endl;
    }
    return 0;
}
