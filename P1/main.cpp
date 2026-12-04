#include <iostream>
using namespace std;

int primeraCaries(int *arr,int ini,int fin,int t) {
    if (ini>fin) return ini;
    int mid=(ini+fin)/2;
    if (arr[mid]<t) return primeraCaries(arr,ini,mid-1,t);
    return primeraCaries(arr,mid+1,fin,t);
}

int main() {

    int arr[]={98, 95, 93, 90, 72, 60, 55, 50};
    int n=sizeof(arr)/sizeof(arr[0]);
    int t=80;

    int pos=primeraCaries(arr,0,n-1,t);

    if (pos == n) cout << "No se detecta caries clinica." << endl;
    else {
        cout << "Primera zona con caries clinica detectada en la posicion " << pos << endl;
        cout << "Densidad Registrada: " << arr[pos] << endl;
    }

    return 0;
}