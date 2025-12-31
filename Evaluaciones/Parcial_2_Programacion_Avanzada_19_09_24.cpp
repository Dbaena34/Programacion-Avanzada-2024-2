/*1.Para la siguiente imagen asuma que su representación es la matriz de pixeles “matriz_imagen” de valores reales.
La matriz  debe ser declarada en el main() y tiene los siguientes valores:
Matriz
	double matriz_imagen[10][10] =
{
  {234, 220, 29 , 228, 90 , 236, 89 , 241, 178,	155},
  {136, 21 , 58 , 1  , 159, 108, 146, 225, 7  ,	154},
  {122, 77 , 218, 1  , 254, 8  , 2  , 143, 161,	115},
  {95 , 171, 87 , 49 , 50 , 48 , 87 , 118, 221,	192},
  {1  , 127, 244, 60 , 141, 175, 2  , 146, 181,	53 },
  {174, 112, 9  , 186, 157, 128, 2  , 51 , 143,	87 },
  {189, 78 , 3  , 236, 2  , 91 , 169, 241, 117,	151},
  {94 , 151, 77 , 109, 148, 173, 211, 52 , 83 ,	2  },
  {20 , 135, 3  , 146, 2  , 112, 202, 83 , 2  ,	19 },
  {179, 1  , 178, 252, 2  , 59 , 80 , 1  , 52 ,	215}
};
Crear un algoritmo que articule las siguientes funciones:
1.(50%) Función 1 
    [25%] Crear una función que reciba como parámetro de entrada la matriz. Normalizar los valores de la matriz dividiendo 
cada uno de sus valores por el valor de 255 y reasignar estos valores a la misma matriz. Mostrar la matriz normalizada 
desde la función. 

    [25%] La función debe devolver por su parámetro de salida el promedio de los valores de la matriz normalizada. 
    Recibir el valor promedio de la función en el programa principal y mostrarlo por consola. 

La siguiente línea de código le puede ayudar a visualizar la matriz en consola redondeando los valores a dos cifras 
decimales  cout << setw(8) <<round(mat[i][j]*100.0)/100.0;//Recuerde  la librería iomanip para el “setw()”

2.(50%) Función 2
    
    [25%] Crear una función que reciba como parámetros de entrada la matriz normalizada y el promedio anterior.
    En la función para cada elemento, restar el promedio y reasignar estos valores a la matriz según lo siguiente: 
    si el valor de la resta es negativo poner el valor en 0. Si el valor de la resta es mayor a 0.2, poner un 1. 
    Mostrar la matriz antes de la reasignación de ceros y unos, y después del proceso de reasignación. 
    Mostrar las matrices dentro de la función. 
    
    [25%]adicionalmente, la función también debe retornar al programa principal un vector con la cuenta de cuantos 
    ‘unos’ hay por columna de la matriz de unos y ceros. Mostrar el vector con las cuentas en el main().*/

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Prototipos de funciones
void normalizarMatriz(double matriz[10][10], double promedio);
void procesarMatriz(double matriz[10][10], double promedio, int cuentaUnos[10]);

int main()
{   
    double matriz_imagen[10][10] =
    {
      {234, 220, 29 , 228, 90 , 236, 89 , 241, 178,	155},
      {136, 21 , 58 , 1  , 159, 108, 146, 225, 7  ,	154},
      {122, 77 , 218, 1  , 254, 8  , 2  , 143, 161,	115},
      {95 , 171, 87 , 49 , 50 , 48 , 87 , 118, 221,	192},
      {1  , 127, 244, 60 , 141, 175, 2  , 146, 181,	53 },
      {174, 112, 9  , 186, 157, 128, 2  , 51 , 143,	87 },
      {189, 78 , 3  , 236, 2  , 91 , 169, 241, 117,	151},
      {94 , 151, 77 , 109, 148, 173, 211, 52 , 83 ,	2  },
      {20 , 135, 3  , 146, 2  , 112, 202, 83 , 2  ,	19 },
      {179, 1  , 178, 252, 2  , 59 , 80 , 1  , 52 ,	215}
    }; //La dio el profe

    double promedio = 0.0; // Almacenar el promedio de la matriz normalizada
    int cuentaUnos[10] = { 0 }; //Almacenar la cuenta de 'unos' por columna

    normalizarMatriz(matriz_imagen, promedio); // Normalizacion de la matriz y calculo del promedio
    procesarMatriz(matriz_imagen, promedio, cuentaUnos);//Reasignar ceros y unos

    cout << "Cuenta de 'unos' por columna:" << endl;
    for (int i = 0; i < 10; i++) {
        cout << "Columna " << i + 1 << ": " << cuentaUnos[i] << endl;
    }
    return 0;
}

// Función 1:
void normalizarMatriz(double matriz[10][10], double promedio) {
    double suma = 0.0;

    cout << "Matriz normalizada: " << endl;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            matriz[i][j] = matriz[i][j] / 255.0;
            suma = suma + matriz[i][j];
            cout << setw(8) << round(matriz[i][j] * 100.0) / 100.0; // Mostrar la matriz normalizada
        }
        cout << endl;
    }
    promedio = suma / (100); // Calcular el promedio de la matriz
    cout << "Promedio de la matriz normalizada: " << promedio << endl;
}

// Funcion 2:
void procesarMatriz(double matriz[10][10], double promedio, int cuentaUnos[10]) {
    cout << "Matriz reasignada con ceros y unos:" << endl;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            // Cambio de valores: 0 si el valor es menor o igual al promedio, 1 si es mayor a 0.2
            double resta = 0.0;
            resta = matriz[i][j] - promedio;
            if (resta > 0.2) {
                matriz[i][j] = 1;
                cuentaUnos[j]++; // Contar 'unos' por columna
            }
            else {
                matriz[i][j] = 0;
            }
            cout << setw(8) << matriz[i][j]; // Mostrar la matriz reasignada
        }
        cout << endl;
    }
}