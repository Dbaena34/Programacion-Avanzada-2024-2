#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>

using namespace std;

// Estructura para almacenar datos de cada empleado
struct Empleado {
    string nombre, sexo;
    long salario_mensual[12]; // Salarios de cada mes (12 meses)
};

// Prototipos de funciones para organizar el código
int cargar_datos(Empleado emp[]);
void imprimir_datos(Empleado emp[], int nemp);
int nuevo_empleado(Empleado emp[], int nemp);
void analisis_de_salario_prom_M_m(Empleado emp[], int nemp);
void filtrar_meses_mayores_millon(Empleado emp[], int nemp);
void guardar_actualizar(Empleado emp[], int nemp, int empleados_cargados);

int main() {
    int nemp = 0, empleados_cargados = 0; // Contadores de empleados
    int opt; // Opción seleccionada en el menú
    Empleado base_datos_empleados[100]; // Arreglo de empleados

    // Cargar los datos desde el archivo si existen
    nemp = cargar_datos(base_datos_empleados);
    empleados_cargados = nemp;

    do {
        system("cls"); // Limpiar la pantalla (solo Windows)
        // Desplegar el menú de opciones
        cout << "Menu" << endl;
        cout << "1. Ver lista de los empleados inscritos." << endl;
        cout << "2. Ingresar datos nuevos de empleados." << endl;
        cout << "3. Analizar salario (Mayor y menor salario promedio)." << endl;
        cout << "4. Filtrar meses salarios superiores a 1.000.000 por empleado" << endl;
        cout << "5. Guardar datos y actualizar base de datos" << endl;
        cout << "6. Salir" << endl;
        cout << "Elija una opcion: ";
        cin >> opt;

        system("cls"); // Limpiar la pantalla antes de ejecutar la opción

        // Estructura de control para seleccionar la opción del menú
        switch (opt) {
        case 1:
            // Mostrar la lista de empleados
            imprimir_datos(base_datos_empleados, nemp);
            system("pause"); // Pausar la ejecución para leer los datos
            break;
        case 2:
            // Ingresar un nuevo empleado
            nemp = nuevo_empleado(base_datos_empleados, nemp);
            system("pause");
            break;
        case 3:
            // Analizar el salario promedio (mayor y menor)
            analisis_de_salario_prom_M_m(base_datos_empleados, nemp);
            system("pause");
            break;
        case 4:
            // Filtrar meses con salario superior a 1.000.000
            filtrar_meses_mayores_millon(base_datos_empleados, nemp);
            system("pause");
            break;
        case 5:
            // Guardar y actualizar la base de datos
            guardar_actualizar(base_datos_empleados, nemp, empleados_cargados);
            system("pause");
            break;
        case 6:
            // Salir del programa
            cout << "Saliendo del programa..." << endl;
            break;
        default:
            // Mensaje de error para opción inválida
            cout << "Opcion no valida" << endl;
            system("pause");
            break;
        }
    } while (opt != 6); // Continuar mostrando el menú hasta que se elija "Salir"

    return 0;
}

// Cargar datos de empleados desde un archivo
int cargar_datos(Empleado emp[]) {
    int nemp = 0; // Inicializar contador de empleados
    ifstream archivo_de_datos("Datos.txt"); // Abrir archivo en modo lectura

    // Verificar si el archivo se abrió correctamente
    if (!archivo_de_datos.is_open()) {
        cout << "Falla al abrir el archivo" << endl;
        system("pause");
        return 0; // Retornar 0 si no se puede abrir
    }

    string line, str_salario;
    // Leer los datos del archivo línea por línea
    while (getline(archivo_de_datos, line)) {
        stringstream ss(line); // Convertir la línea en un stream para procesarla
        getline(ss, emp[nemp].nombre, ','); // Leer nombre hasta la coma
        getline(ss, emp[nemp].sexo, ','); // Leer sexo hasta la coma
        // Leer los 12 salarios mensuales
        for (int i = 0; i < 12; i++) {
            getline(ss, str_salario, ',');
            emp[nemp].salario_mensual[i] = stol(str_salario); // Convertir salario a long
        }
        nemp++; // Incrementar el contador de empleados
    }

    archivo_de_datos.close(); // Cerrar el archivo
    return nemp; // Retornar el número de empleados cargados
}

// Imprimir los datos de todos los empleados
void imprimir_datos(Empleado emp[], int nemp) {
    // Encabezados de la tabla
    cout << setw(12) << "Nombre" << setw(12) << "Sexo";
    for (int i = 1; i <= 12; i++) {
        cout << setw(12) << "Mes " << i; // Mostrar encabezados de los 12 meses
    }
    cout << endl;

    // Imprimir datos de cada empleado
    for (int i = 0; i < nemp; i++) {
        cout << setw(12) << emp[i].nombre << setw(12) << emp[i].sexo;
        for (int j = 0; j < 12; j++) {
            cout << setw(12) << emp[i].salario_mensual[j]; // Mostrar salarios mensuales
        }
        cout << endl;
    }
}

// Ingresar nuevos empleados al sistema
int nuevo_empleado(Empleado emp[], int nemp) {
    int n_emp = 0; // Número de nuevos empleados a ingresar
    cout << "Introduzca el numero de empleados nuevos: ";
    cin >> n_emp;

    // Ingresar datos para cada nuevo empleado
    for (int i = nemp; i < nemp + n_emp; i++) {
        cin.ignore(); // Limpiar el buffer de entrada
        cout << "Nombre [" << i + 1 << "]: ";
        getline(cin, emp[i].nombre); // Ingresar el nombre del empleado
        cout << "Sexo [" << i + 1 << "]: ";
        cin >> emp[i].sexo; // Ingresar el sexo
        cout << "Salario mes a mes" << endl;
        // Ingresar salarios para los 12 meses
        for (int j = 0; j < 12; j++) {
            cout << "Mes [" << j + 1 << "]: ";
            cin >> emp[i].salario_mensual[j];
        }
        cout << endl;
    }

    return nemp + n_emp; // Actualizar el número total de empleados
}

// Analizar salarios (mayor y menor promedio)
void analisis_de_salario_prom_M_m(Empleado emp[], int nemp) {
    float salario_prom[100]; // Arreglo para almacenar promedios
    int pmay = 0, pmen = 0; // Índices para mayor y menor salario
    float mayor = 0, menor = 9999999; // Inicializar valores para comparaciones

    // Calcular el salario promedio de cada empleado
    for (int i = 0; i < nemp; i++) {
        float sum = 0;
        for (int j = 0; j < 12; j++) {
            sum += emp[i].salario_mensual[j]; // Sumar salarios de los 12 meses
        }
        salario_prom[i] = sum / 12; // Calcular promedio
    }

    // Encontrar el mayor y menor salario promedio
    for (int i = 0; i < nemp; i++) {
        if (salario_prom[i] > mayor) {
            mayor = salario_prom[i]; // Actualizar mayor salario
            pmay = i; // Guardar índice del empleado con mayor salario
        }
        if (salario_prom[i] < menor) {
            menor = salario_prom[i]; // Actualizar menor salario
            pmen = i; // Guardar índice del empleado con menor salario
        }
    }

    // Mostrar resultados
    cout << emp[pmay].nombre << " tiene el MAYOR salario promedio: " << mayor << endl;
    cout << emp[pmen].nombre << " tiene el MENOR salario promedio: " << menor << endl;
}

// Filtrar meses con salario superior a 1.000.000
void filtrar_meses_mayores_millon(Empleado emp[], int nemp) {
    string nombre_buscar;
    cout << "Digite el nombre del empleado a buscar: ";
    cin.ignore();
    getline(cin, nombre_buscar); // Leer nombre del empleado a buscar

    // Buscar el empleado en la base de datos
    for (int i = 0; i < nemp; i++) {
        if (emp[i].nombre == nombre_buscar) {
            cout << "Meses con salarios superiores a 1.000.000 para " << emp[i].nombre << ":" << endl;
            for (int j = 0; j < 12; j++) {
                if (emp[i].salario_mensual[j] >= 1000000) {
                    cout << "Mes [" << j + 1 << "] con salario: " << emp[i].salario_mensual[j] << endl;
                }
            }
            return; // Salir de la función al encontrar el empleado
        }
    }
    // Mostrar mensaje si no se encontró el empleado
    cout << "Empleado no encontrado." << endl;
}

// Guardar y actualizar los datos en el archivo
void guardar_actualizar(Empleado emp[], int nemp, int empleados_cargados) {
    ofstream dato_salida("Datos.txt"); // Abrir archivo en modo escritura

    // Guardar datos de los empleados existentes y nuevos
    for (int i = 0; i < nemp; i++) {
        dato_salida << emp[i].nombre << ',' << emp[i].sexo;
        for (int j = 0; j < 12; j++) {
            dato_salida << ',' << emp[i].salario_mensual[j]; // Escribir los salarios
        }
        dato_salida << endl; // Finalizar la línea para cada empleado
    }
    dato_salida.close(); // Cerrar el archivo
}
