/*Desarrollar el siguiente examen en C++ y parametrizar las funciones según se requiera.
 Leer con detalle todo el examen para entender la estructura que se debe construir antes de empezar. 
 NO ESTA PERMITIDO EL ESO DE LA LIBRERÍA VECTOR, NI PUNTEROS.
 
 1. 1.Para las siguientes tres imágenes se tiene sus canales RGB como se presenta a continuación:
Las matrices tienen los siguientes valores en intensidades de colores:

    #include<iostream>
    #include<iomanip>
    #include<cmath>
    using namespace std;

    struct imagen {
        float R[5][5], G[5][5], B[5][5];
    }; 


    int main() {

    imagen imagenes[3] = {
        {//inicio imagen 1
        {	//inicio imagen R
            {21,	58,	1,	159,	108},
            {77,	218,	238,	254,	8},
            {171,	87,	49,	50,	48},
            {127,	244,	60,	141,	175},
            {112,	119,	186,	157,	128}
        },
        {	//inicio imagen G
            {157,	128,	246,	51,	143},
            {234,	91,	169,	241,	117},
            {148,	173,	211,	52,	83},
            {212,	112,	202,	83,	206},
            {222,	59,	180,	194,	152}
        },
        {	//inicio imagen B
            {159,	108,	146,	225,	7},
            {254,	18,	230,	143,	161},
            {50,	48,	187,	118,	221},
            {141,	175,	200,	146,	181},
            {157,	128,	246,	151,	143}
        }
        },//fin imagen 1
        {//inicio imagen 2
        {	//inicio imagen R
            {97,	211,	107,	18,	194},
            {84,	172,	158,	120,	87},
            {66,	121,	120,	253,	209},
            {130,	125,	153,	167,	253},
            {188,	186,	200,	208,	74}
        },
        {	//inicio imagen G
            { 130,	25,	153,	167,	253},
            { 188,	186,	200,	208,	174},
            { 247,	202,	115,	146,	170},
            { 185,	115,	236,	125,	178},
            { 226,	98,	144,	154,	223}

        },
        {	//inicio imagen B
            {120,	253,	209,	29,	163},
            {153,	167,	253,	198,	151},
            {200,	208,	174,	198,	118},
            {115,	146,	170,	209,	182},
            {236,	125,	178,	174,	104}
        }
        },//fin imagen 2
        {//inicio imagen 3
        {	//inicio imagen R
            {175,	234,	246,	161,	99},
            {33,	228,	72,	151,	162},
            {177,	175,	104,	127,	191},
            {162,	47,	54,	66,	115},
            {171,	185,	14,	200,	124}
        },
        {	//inicio imagen G
            {249,	94,	152,	32,	3},
            {215,	175,	234,	246,	161},
            {218,	133,	228,	12,	51},
            {230,	177,	175,	104,	127},
            {113,	162,	147,	154,	66}
        },
        {	//inicio imagen B
            {113,	162,	147,	154,	66},
            {88,	171,	185,	114,	200},
            {250,	150,	153,	100,	160},
            {32,	243,	178,	156,	133},
            {233,	235,	147,	139,	120}
        }
        }//fin imagen 3
    };//Fin inicialización de imágenes
    cout << imagenes[2].B[4][4] << endl;
    return 0;
    }

Crear un algoritmo que articule las siguientes funciones:
1.(50%) Para cada canal RGB de imagen (matriz) se debe sacar el píxel promedio por color. Estos valores deben ser guardados en 
una matriz [3][3] de la siguiente manera. 

		                    Imagen [0]	Imagen [1]	Imagen [2]
    Matriz_pxl=	Matriz R			
	Matriz G			
	Matriz B			
	
Se debe crear una función que reciba la estructura con las tres imágenes y devolver por referencia la matriz con los promedios 
por intensidad de color. Para acceder a la matriz de cada canal utilizar la sintaxis imagen imagenes [k].r[i][j]
Mostrar la matriz en el main();
    Estructura y representación-manipulación de la imagen (10%)
    Función para calcular el promedio (20%)
    Manipulación de matrices y promedio (10%)
    Uso de referencias (5%)
    Mostrar la matriz en el main() (5%)
 
2.(50%) Para cada imagen RGB, cambiar la imagen a escala de grises. Para hacer esto, las matrices RGB deben ser promediadas. 
Esto quiere decir que, para un pixel RGB de una imagen, se debe sumar los tres pixeles RGB y dividir entre 3. Como resultante 
debe quedar una matriz de un canal para cada imagen.

3.Crear una función que permita ingresar la estructura de las imágenes. Internamente en la función crear otra variable
 tipo imagen para devolver las imágenes en escala de grises. En los canales RGB de la nueva variable tipo imagen devolver
  los valores de las matrices en escala de grises. Imprimir las tres matrices de las escalas de grises en el main(); 
  devolver esto por el parámetro de salida de la función, no referencia. 


    Estructura y representación-manipulación de las imágenes (10%)
    Función para calcular imágenes grises (20%)
    Manipulación de estructura y promedio (10%)
    Uso de parámetro de salida (5%)
    Mostrar las matrices en escala de gris en el main() (5%)

*/

// Parcial_3.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <iomanip>
using namespace std;

struct imagen {
    float R[5][5], G[5][5], B[5][5];
};

//Declaracion Calcular Promedios
void calcularPromedios(const imagen imagenes[], float matrizPromedios[3][3]);
//Declaracion covertirEscalaGrises
imagen convertirEscalaGrises(const imagen imagenes[]);
// Funcion para convertir las imagenes RGB a escala de grises


//Declaracion Funcion para imprimir una matriz 5x5 
void imprimirMatriz(float matriz[5][5], const string& nombreCanal);


int main() {
    imagen imagenes[3] = {
        {// Inicio imagen 1
            {   // Canal R
                {21, 58, 1, 159, 108},
                {77, 218, 238, 254, 8},
                {171, 87, 49, 50, 48},
                {127, 244, 60, 141, 175},
                {112, 119, 186, 157, 128}
            },
            {   // Canal G
                {157, 128, 246, 51, 143},
                {234, 91, 169, 241, 117},
                {148, 173, 211, 52, 83},
                {212, 112, 202, 83, 206},
                {222, 59, 180, 194, 152}
            },
            {   // Canal B
                {159, 108, 146, 225, 7},
                {254, 18, 230, 143, 161},
                {50, 48, 187, 118, 221},
                {141, 175, 200, 146, 181},
                {157, 128, 246, 151, 143}
            }
        }, // Fin imagen 1
        {// Inicio imagen 2
            {   // Canal R
                {97, 211, 107, 18, 194},
                {84, 172, 158, 120, 87},
                {66, 121, 120, 253, 209},
                {130, 125, 153, 167, 253},
                {188, 186, 200, 208, 74}
            },
            {   // Canal G
                {130, 25, 153, 167, 253},
                {188, 186, 200, 208, 174},
                {247, 202, 115, 146, 170},
                {185, 115, 236, 125, 178},
                {226, 98, 144, 154, 223}
            },
            {   // Canal B
                {120, 253, 209, 29, 163},
                {153, 167, 253, 198, 151},
                {200, 208, 174, 198, 118},
                {115, 146, 170, 209, 182},
                {236, 125, 178, 174, 104}
            }
        }, // Fin imagen 2
        {// Inicio imagen 3
            {   // Canal R
                {175, 234, 246, 161, 99},
                {33, 228, 72, 151, 162},
                {177, 175, 104, 127, 191},
                {162, 47, 54, 66, 115},
                {171, 185, 14, 200, 124}
            },
            {   // Canal G
                {249, 94, 152, 32, 3},
                {215, 175, 234, 246, 161},
                {218, 133, 228, 12, 51},
                {230, 177, 175, 104, 127},
                {113, 162, 147, 154, 66}
            },
            {   // Canal B
                {113, 162, 147, 154, 66},
                {88, 171, 185, 114, 200},
                {250, 150, 153, 100, 160},
                {32, 243, 178, 156, 133},
                {233, 235, 147, 139, 120}
            }
        } // Fin imagen 3
    };

    // Matriz para guardar los promedios
    float matrizPromedios[3][3];

    // Calcular los promedios de cada canal RGB de las imágenes
    calcularPromedios(imagenes, matrizPromedios);

    // Mostrar la matriz de promedios
    cout << "Matriz de Promedios por Canal:\n";
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << setw(10) << fixed << setprecision(2) << matrizPromedios[i][j] << " ";
        }
        cout << endl;
    }

    // Convertir las imagenes a escala de grises
    imagen imagenGris = convertirEscalaGrises(imagenes);

    // Mostrar las imagenes en escala de grises
    cout << "Imagenes en Escala de Grises:\n";
    for (int k = 0; k < 3; k++) {
        cout << "Imagen " << k + 1 << ":\n";
        imprimirMatriz(imagenGris.R, "Grises");
        cout << endl;
    }

    return 0;
}

// Función para calcular el promedio de cada canal (R, G, B) de cada imagen
void calcularPromedios(const imagen imagenes[], float matrizPromedios[3][3]) {
    for (int k = 0; k < 3; k++) { // Recorre las 3 imágenes
        float sumaR = 0, sumaG = 0, sumaB = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                sumaR += imagenes[k].R[i][j];
                sumaG += imagenes[k].G[i][j];
                sumaB += imagenes[k].B[i][j];
            }
        }
        matrizPromedios[0][k] = sumaR / 25.0; // Promedio R
        matrizPromedios[1][k] = sumaG / 25.0; // Promedio G
        matrizPromedios[2][k] = sumaB / 25.0; // Promedio B
    }
}
imagen convertirEscalaGrises(const imagen imagenes[]) {
    imagen imagenGris;
    for (int k = 0; k < 3; k++) { // Recorre las 3 imágenes
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                // Calcula el promedio de los valores R, G y B para cada pixel
                float promedio = 0;
                promedio = (imagenes[k].R[i][j] + imagenes[k].G[i][j] + imagenes[k].B[i][j]) / 3.0;
                // Asigna el valor promedio a los 3 canales en escala de grises
                imagenGris.R[i][j] = promedio;
                imagenGris.G[i][j] = promedio;
                imagenGris.B[i][j] = promedio;
            }
        }
    }
    return imagenGris; // Retorna la imagen en escala de grises
}

//Funcion para imprimir una matriz 5x5 
void imprimirMatriz(float matriz[5][5], const string& nombreCanal) {
    cout << "Canal " << nombreCanal << ":\n";
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            cout << setw(6) << fixed << setprecision(1) << matriz[i][j] << " ";
        }
        cout << endl;
    }
}
