#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    ofstream archivo("stock.txt", ios::out);
    string codigo;
    int nivelMin, nivelAct;
    double precio;
    string nombre;

    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return 1;
    }

    cout << "-----CONTROL DE EXISTENCIAS-----" << endl;
    cout << "Ingrese el codigo del articulo: "; cin >> codigo;
    cout << "Nivel minimo de existencias: "; cin >> nivelMin;
    cout << "Nivel Actual de existencias: "; cin >> nivelAct;
    cout << "Ingrese el precio unitario: "; cin >> precio;
    cout << "Nombre del proveedor: "; cin >> nombre;

    archivo << codigo << "; " << nivelMin << "; " << nivelAct << "; " << precio << "; " << nombre << endl;
    if (nivelAct < nivelMin) {
        cout << "HACER PEDIDO." << endl;
    }
    cout << "Articulos que requieren reposicion:" << 
    archivo.close();
    cout << "Datos almacenados correctamente." << endl;
    
    return 0;
}

