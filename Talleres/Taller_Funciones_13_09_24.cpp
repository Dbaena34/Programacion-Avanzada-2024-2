#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>

using namespace std;

struct Empleado {
    string nombre, sexo;
    long salario_mensual[12];
};

// Prototipos de funciones
int cargar_datos(Empleado emp[]);
void imprimir_datos(Empleado emp[], int nemp);
int nuevo_empleado(Empleado emp[], int nemp);
void analisis_de_salario_prom_M_m(Empleado emp[], int nemp);
void filtrar_meses_mayores_millon(Empleado emp[], int nemp);
void guardar_actualizar(Empleado emp[], int nemp, int empleados_cargados);

int main() {
    int nemp = 0, empleados_cargados = 0;
    int opt; // Opción del menú
    Empleado base_datos_empleados[100];

    // Cargar datos desde archivo
    nemp = cargar_datos(base_datos_empleados);
    empleados_cargados = nemp;

    do {
        system("cls");
        cout << "Menu" << endl;
        cout << "1. Ver lista de los empleados inscritos." << endl;
        cout << "2. Ingresar datos nuevos de empleados." << endl;
        cout << "3. Analizar salario (Mayor y menor salario promedio)." << endl;
        cout << "4. Filtrar meses salarios superiores a 1.000.000 por empleado" << endl;
        cout << "5. Guardar datos y actualizar base de datos" << endl;
        cout << "6. Salir" << endl;
        cout << "Elija una opcion: ";
        cin >> opt;

        system("cls");

        switch (opt) {
            case 1:
                imprimir_datos(base_datos_empleados, nemp);
                system("pause");
                break;
            case 2:
                nemp = nuevo_empleado(base_datos_empleados, nemp);
                system("pause");
                break;
            case 3:
                analisis_de_salario_prom_M_m(base_datos_empleados, nemp);
                system("pause");
                break;
            case 4:
                filtrar_meses_mayores_millon(base_datos_empleados, nemp);
                system("pause");
                break;
            case 5:
                guardar_actualizar(base_datos_empleados, nemp, empleados_cargados);
                system("pause");
                break;
            case 6:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida" << endl;
                system("pause");
                break;
        }
    } while (opt != 6);

    return 0;
}

// Función para cargar los datos desde un archivo
int cargar_datos(Empleado emp[]) {
    int nemp = 0; // Número de empleados
    ifstream archivo_de_datos("Datos.txt"); // Abrir archivo

    if (!archivo_de_datos.is_open()) {
        cout << "Falla al abrir el archivo" << endl;
        system("pause");
        return 0;
    }

    string line, str_salario;
    while (getline(archivo_de_datos, line)) {
        stringstream ss(line);
        getline(ss, emp[nemp].nombre, ',');
        getline(ss, emp[nemp].sexo, ',');
        for (int i = 0; i < 12; i++) {
            getline(ss, str_salario, ',');
            emp[nemp].salario_mensual[i] = stol(str_salario);
        }
        nemp++;
    }

    archivo_de_datos.close();
    return nemp;
}

// Función para imprimir los datos de los empleados
void imprimir_datos(Empleado emp[], int nemp) {
    cout << setw(12) << "Nombre" << setw(12) << "Sexo";
    for (int i = 1; i <= 12; i++) {
        cout << setw(12) << "Mes " << i;
    }
    cout << endl;

    for (int i = 0; i < nemp; i++) {
        cout << setw(12) << emp[i].nombre << setw(12) << emp[i].sexo;
        for (int j = 0; j < 12; j++) {
            cout << setw(12) << emp[i].salario_mensual[j];
        }
        cout << endl;
    }
}

// Función para ingresar nuevos empleados
int nuevo_empleado(Empleado emp[], int nemp) {
    int n_emp = 0;
    cout << "Introduzca el numero de empleados nuevos: ";
    cin >> n_emp;

    for (int i = nemp; i < nemp + n_emp; i++) {
        cin.ignore();
        cout << "Nombre [" << i + 1 << "]: ";
        getline(cin, emp[i].nombre);
        cout << "Sexo [" << i + 1 << "]: ";
        cin >> emp[i].sexo;
        cout << "Salario mes a mes" << endl;
        for (int j = 0; j < 12; j++) {
            cout << "Mes [" << j + 1 << "]: ";
            cin >> emp[i].salario_mensual[j];
        }
        cout << endl;
    }

    return nemp + n_emp;
}

// Función para analizar los salarios de los empleados (mayor y menor promedio)
void analisis_de_salario_prom_M_m(Empleado emp[], int nemp) {
    float salario_prom[100];
    int pmay = 0, pmen = 0;
    float mayor = 0, menor = 9999999;

    // Calcular promedio de salarios para cada empleado
    for (int i = 0; i < nemp; i++) {
        float sum = 0;
        for (int j = 0; j < 12; j++) {
            sum += emp[i].salario_mensual[j];
        }
        salario_prom[i] = sum / 12;
    }

    // Identificar el mayor y menor salario promedio
    for (int i = 0; i < nemp; i++) {
        if (salario_prom[i] > mayor) {
            mayor = salario_prom[i];
            pmay = i;
        }
        if (salario_prom[i] < menor) {
            menor = salario_prom[i];
            pmen = i;
        }
    }

    cout << emp[pmay].nombre << " tiene el MAYOR salario promedio: " << mayor << endl;
    cout << emp[pmen].nombre << " tiene el MENOR salario promedio: " << menor << endl;
}

// Función para filtrar los meses donde el salario supera 1.000.000
void filtrar_meses_mayores_millon(Empleado emp[], int nemp) {
    string nombre_buscar;
    cout << "Digite el nombre del empleado a buscar: ";
    cin.ignore();
    getline(cin, nombre_buscar);

    for (int i = 0; i < nemp; i++) {
        if (emp[i].nombre == nombre_buscar) {
            cout << "Meses donde " << emp[i].nombre << " tuvo un salario mayor a 1.000.000: ";
            for (int j = 0; j < 12; j++) {
                if (emp[i].salario_mensual[j] >= 1000000) {
                    cout << "Mes " << j + 1 << " ";
                }
            }
            cout << endl;
            return;
        }
    }
    cout << "Empleado no encontrado." << endl;
}

// Función para guardar y actualizar la base de datos
void guardar_actualizar(Empleado emp[], int nemp, int empleados_cargados) {
    ofstream dato_salida("Datos.txt", ofstream::out | ofstream::app);

    for (int i = empleados_cargados; i < nemp; i++) {
        dato_salida << emp[i].nombre << "," << emp[i].sexo << ",";
        for (int j = 0; j < 12; j++) {
            dato_salida << emp[i].salario_mensual[j];
            if (j < 11) dato_salida << ",";
        }
        dato_salida << endl;
    }
    dato_salida.close();
}
