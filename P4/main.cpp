#include <iostream>
using namespace std;

#include "BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h"
#include "BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.h"


int alturaNodo(NodoArbolBinarioBusqueda *parbol) {
    if (esNodoVacio(parbol)) return 0;
    return parbol->elemento.altura;
}

int factor_balance(NodoArbolBinarioBusqueda *parbol) {
    if (esNodoVacio(parbol)) return 0;
    int altizq=alturaNodo(parbol->izquierda);
    int altder=alturaNodo(parbol->derecha);
    return altizq-altder;
}

void creaEle(ElementoArbolBinarioBusqueda &ele, int dni) {
    ele.dni = dni;
    ele.altura=1;
}

void enOrden(NodoArbolBinarioBusqueda *raiz) {
    if (raiz == nullptr) return;
    enOrden(raiz->izquierda);
    cout << raiz->elemento.dni
         << "(h:" << raiz->elemento.altura << ") ";
    enOrden(raiz->derecha);
}

NodoArbolBinarioBusqueda *rotaDer(NodoArbolBinarioBusqueda *y) {
    NodoArbolBinarioBusqueda *x=y->izquierda;
    NodoArbolBinarioBusqueda *aux=x->derecha;
    x->derecha=y;
    y->izquierda=aux;
    y->elemento.altura=1+max(alturaNodo(y->izquierda),alturaNodo(y->derecha));
    x->elemento.altura=1+max(alturaNodo(x->izquierda),alturaNodo(x->derecha));
    return x;
}

NodoArbolBinarioBusqueda *rotaIzq(NodoArbolBinarioBusqueda *x) {
    NodoArbolBinarioBusqueda *y=x->derecha;
    NodoArbolBinarioBusqueda *aux=y->izquierda;
    y->izquierda=x;
    x->derecha=aux;
    x->elemento.altura=1+max(alturaNodo(x->izquierda),alturaNodo(x->derecha));
    y->elemento.altura=1+max(alturaNodo(y->izquierda),alturaNodo(y->derecha));
    return y;
}

NodoArbolBinarioBusqueda *insertarAVL(NodoArbolBinarioBusqueda *nodo,
    ElementoArbolBinarioBusqueda &ele) {
    if (esNodoVacio(nodo)) {
        plantarNodoArbolBinario(nodo,nullptr,ele,nullptr);
        return nodo;
    }
    if (ele.dni<nodo->elemento.dni) {
        nodo->izquierda=insertarAVL(nodo->izquierda,ele);
    } else if (ele.dni>nodo->elemento.dni) {
        nodo->derecha=insertarAVL(nodo->derecha,ele);
    } else {
        return nodo;
    }
    nodo->elemento.altura=1+max(alturaNodo(nodo->izquierda),alturaNodo(nodo->derecha));
    int fb=factor_balance(nodo);
    if (fb>1 and ele.dni<nodo->izquierda->elemento.dni) {
        return rotaDer(nodo);
    }
    if (fb<-1 and ele.dni>nodo->derecha->elemento.dni) {
        return rotaIzq(nodo);
    }
    if (fb>1 and ele.dni>nodo->izquierda->elemento.dni) {
        return rotaDer(nodo);
    }
    if (fb<-1 and ele.dni<nodo->derecha->elemento.dni) {
        return rotaIzq(nodo);
    }
    return nodo;
}

NodoArbolBinarioBusqueda* deleteAVLNode(NodoArbolBinarioBusqueda *nodo, int dni) {
    if (esNodoVacio(nodo)) return nodo;
    if (dni < nodo->elemento.dni) {
        nodo->izquierda = deleteAVLNode(nodo->izquierda, dni);
    }
    else if (dni > nodo->elemento.dni) {
        nodo->derecha = deleteAVLNode(nodo->derecha, dni);
    }
    else {
        if (not nodo->izquierda or not nodo->derecha) {
            NodoArbolBinarioBusqueda* temp = nodo->izquierda ? nodo->izquierda : nodo->derecha;
            if (esNodoVacio(temp)) {
                temp = nodo;
                nodo = nullptr;
            }
            else {
                *nodo = *temp;
            }
            delete temp;
        }
        else {
            NodoArbolBinarioBusqueda* temp = minimoArbol(nodo->derecha);
            nodo->elemento = temp->elemento;
            nodo->derecha = deleteAVLNode(nodo->derecha, temp->elemento.dni);
        }
    }
    if (esNodoVacio(nodo)) return nodo;
    int balance = factor_balance(nodo);
    if (balance > 1 and factor_balance(nodo->izquierda) >= 0) {
        return rotaDer(nodo);
    }
    if (balance > 1 and factor_balance(nodo->izquierda) < 0) {
        nodo->izquierda = rotaIzq(nodo->izquierda);
        return rotaDer(nodo);
    }
    if (balance < -1 and factor_balance(nodo->derecha) <= 0) {
        return rotaIzq(nodo);
    }
    if (balance < -1 and factor_balance(nodo->derecha) > 0) {
        nodo->derecha = rotaDer(nodo->derecha);
        return rotaIzq(nodo);
    }
    return nodo;
}

int main() {

    int arrDni[]={72649318, 50823147, 81234567, 40987654, 65012345, 94561237, 30124598};
    int n=sizeof(arrDni)/sizeof(arrDni[0]);
    NodoArbolBinarioBusqueda *parbol=nullptr;
    for (int i=0;i<n;i++) {
        ElementoArbolBinarioBusqueda ele{};
        creaEle(ele,arrDni[i]);
        cout<<"Insertar "<<arrDni[i]<<endl;
        parbol=insertarAVL(parbol,ele);
    }

    cout<<"Recorrido in orden del AVL: "<<endl;
    enOrden(parbol);

    deleteAVLNode(parbol,50823147);
    cout<<endl;
    cout<<"Recorrido in orden del AVL: "<<endl;
    enOrden(parbol);

    return 0;
}
