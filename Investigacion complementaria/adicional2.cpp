#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

class Empleado {
private:
    string codigo;
    string nombres;
    string apellidos;
    double salarioBase;
    double salarioNeto;
    string generarCodigo(string nom, int correlativo) {
        string prefijo = "";
        for (int i = 0; i < 2 && i < (int)nom.length(); i++) {
            prefijo += toupper(nom[i]);
        }        
        stringstream ss;
        ss << prefijo << setw(3) << setfill('0') << correlativo;
        return ss.str();
    }
public:
    Empleado() {
        codigo = "";
        nombres = "";
        apellidos = "";
        salarioBase = 0.0;
        salarioNeto = 0.0;
    }

    void registrarDatos(int correlativo) {
        cout << "Nombres: ";
        getline(cin >> ws, nombres);
        cout << "Apellidos: ";
        getline(cin, apellidos);
        cout << "Salario base: S/ ";
        cin >> salarioBase;

        codigo = generarCodigo(nombres, correlativo);
        calcularSalarioNeto();
    }

    void calcularSalarioNeto() {
        double descuentoImpuesto = salarioBase * 0.03;
        double descuentoSeguro = 60.0;
        salarioNeto = salarioBase - descuentoImpuesto - descuentoSeguro;
    }

    void guardarEnArchivo(ofstream &archivo) {
        archivo << codigo << ";"
                << nombres << ";"
                << apellidos << ";"
                << fixed << setprecision(2) << salarioBase << ";"
                << fixed << setprecision(2) << salarioNeto << endl;
    }

    void cargarDatos(string cod, string nom, string ape, double base, double neto) {
        codigo = cod;
        nombres = nom;
        apellidos = ape;
        salarioBase = base;
        salarioNeto = neto;
    }

    string getCodigo() { return codigo; }
    string getNombres() { return nombres; }
    string getApellidos() { return apellidos; }
    double getSalarioBase() { return salarioBase; }
    double getSalarioNeto() { return salarioNeto; }
};

void generarPlanilla(int n) {
    ofstream archivo("planilla.txt", ios::out);
    if (!archivo) {
        cout << "Error al crear el archivo planilla.txt." << endl;
        return;
    }
    Empleado emp;
    for (int i = 1; i <= n; i++) {
        cout << "\n--- Empleado " << i << " ---\n";
        emp.registrarDatos(i);
        emp.guardarEnArchivo(archivo);
    }
    archivo.close();
    cout << "\nPlanilla generada correctamente en planilla.txt.\n";
}

int main() {
    int n;
    cout << "Ingrese la cantidad de empleados a registrar: ";
    cin >> n;

    if (n > 0) {
        generarPlanilla(n);
    } else {
        cout << "Cantidad invalida." << endl;
    }
    return 0;
}
