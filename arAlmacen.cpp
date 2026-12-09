#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>

using namespace std;

int main() {
    string linea, codigo, txtMin, txtAct, txtPrecio, proveedor;
    int nivelMin, nivelAct;
    double precio;
    
    int cantReposicion = 0;
    double valorTotal = 0.0;

    ifstream archivo("stock.txt");
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "CONTROL DE EXISTENCIAS DEL ALMACEN\n\n";
    cout << left << setw(10) << "Codigo" << setw(10) << "Minimo" << setw(10) << "Actual" << setw(12) << "Precio" << setw(25) << "Proveedor" << "Observacion" << endl;
    cout << string(82, '-') << endl;

    while (getline(archivo, linea)) {
        stringstream registro(linea);
        
        if (getline(registro, codigo, ';') && getline(registro, txtMin, ';') && getline(registro, txtAct, ';') && getline(registro, txtPrecio, ';') && getline(registro, proveedor)) {
            nivelMin = stoi(txtMin);
            nivelAct = stoi(txtAct);
            precio = stod(txtPrecio);

            cout << left << setw(10) << codigo << setw(10) << nivelMin << setw(10) << nivelAct << setw(12) << fixed << setprecision(2) << precio << setw(25) << proveedor;

            if (nivelAct < nivelMin) {
                cout << "HACER PEDIDO";
                cantReposicion++;
            } else {
                cout << "-";
            }
            cout << endl;
            valorTotal += (nivelAct * precio);
        }
    }
    archivo.close();

    cout << string(82, '-') << endl;
    cout << "Cantidad de articulos que requieren reposicion: " << cantReposicion << endl;
    cout << "Valor total de las existencias del almacen: S/ " << fixed << setprecision(2) << valorTotal << endl;
    return 0;
}
