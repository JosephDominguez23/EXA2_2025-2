#include <iostream>
using namespace std;

int maximo(int a, int b) { return a > b ? a : b; }

int maxAcumulacion(const int *r, int ini, int fin) {
    if (ini == fin) return r[ini];
    int mid = (ini + fin) / 2;
    int izq = maxAcumulacion(r, ini, mid);
    int der = maxAcumulacion(r, mid + 1, fin);

    int suma = 0, mejorIzq = INT_MIN;
    for (int i = mid; i >= ini; i--) {
        suma += r[i];
        mejorIzq = maximo(mejorIzq, suma);
    }
    suma = 0;
    int mejorDer = INT_MIN;
    for (int j = mid + 1; j <= fin; j++) {
        suma += r[j];
        mejorDer = maximo(mejorDer, suma);
    }
    return maximo(maximo(izq, der), mejorIzq + mejorDer);
}

int buscarRotacion(int arr[][2],int ini,int fin) {
    if (ini==fin) return ini;
    if (arr[ini][0]<arr[fin][0]) return ini;
    int mid=(ini+fin)/2;
    if (arr[mid][0]>arr[fin][0]) return buscarRotacion(arr, mid+1, fin);
    return buscarRotacion(arr, ini, mid);
}

void  procesar(int arr[][2],int n) {
    int pos=buscarRotacion(arr,0,n-1);
    int *riesgos=new int[n];
    for (int i=0;i<n;i++) {
        riesgos[i]=arr[(pos+i)%n][1];
    }
    cout << "Posicion inicial original: " << pos << endl;
    cout << "Maxima acumulacion de riesgo en un intervalo continuo: "
         << maxAcumulacion(riesgos, 0, n - 1) << endl << endl;
}

int main() {

    int arr[][2]={
        {50, 4},
        {60, -1},
        {70, 3},
        {80, -2},
        {10, -4},
        {20, 5},
        {30, 1},
        {40, -2}
    };

    int n=sizeof(arr)/sizeof(arr[0]);

    procesar(arr,n);

    return 0;
}

