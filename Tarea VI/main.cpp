#include <iostream>
#include <string>
using namespace std;

struct Nodo {
    string dato;
    Nodo* siguiente;
};

struct Pila {
    Nodo* tope;
};

void iniciar(Pila &p) {
    p.tope = nullptr;
}

void push(Pila &p, string valor) {
    Nodo* nuevo = new Nodo();
    nuevo->dato = valor;
    nuevo->siguiente = p.tope;
    p.tope = nuevo;
}

string pop(Pila &p) {
    if (p.tope == nullptr) {
        return "";
    }
    string valor = p.tope->dato;
    Nodo* temp = p.tope;
    p.tope = p.tope->siguiente;
    delete temp;
    return valor;
}

bool estaVacia(Pila &p) {
    return p.tope == nullptr;
}

// muestra los elementos de la pila
void mostrar(Pila &p) {
    if (estaVacia(p)) {
        cout << "  (vacia)" << endl;
        return;
    }
    Nodo* actual = p.tope;
    while (actual != nullptr) {
        cout << "  " << actual->dato << endl;
        actual = actual->siguiente;
    }
}

void limpiar(Pila &p) {
    while (!estaVacia(p)) {
        pop(p);
    }
}

int main() {
    Pila acciones, rehacer;
    iniciar(acciones);
    iniciar(rehacer);

    int opcion;
    string accion;


    cout << "\nMynor Arias " << endl;

    do {
        cout << "MENU" << endl;
        cout << "1. Realizar accion" << endl;
        cout << "2. Deshacer" << endl;
        cout << "3. Rehacer" << endl;
        cout << "4. Ver acciones" << endl;
        cout << "5. Ver pila rehacer" << endl;
        cout << "6. Salir" << endl;
        cout << "Opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Escribe la accion: ";
            cin >> accion;
            push(acciones, accion);
            limpiar(rehacer);
            cout << "Accion agregada" << endl;

        } else if (opcion == 2) {
            if (estaVacia(acciones)) {
                cout << "No hay nada que deshacer" << endl;
            } else {
                string sacada = pop(acciones);
                push(rehacer, sacada);
                cout << "Se deshizo: " << sacada << endl;
            }

        } else if (opcion == 3) {
            if (estaVacia(rehacer)) {
                cout << "No hay nada que rehacer" << endl;
            } else {
                string sacada = pop(rehacer);
                push(acciones, sacada);
                cout << "Se rehizo: " << sacada << endl;
            }

        } else if (opcion == 4) {
            cout << "Acciones actuales:" << endl;
            mostrar(acciones);

        } else if (opcion == 5) {
            cout << "Pila de rehacer:" << endl;
            mostrar(rehacer);

        } else if (opcion == 6) {
            cout << "Hasta luego" << endl;

        } else {
            cout << "Opcion invalida" << endl;
        }

    } while (opcion != 6);

    limpiar(acciones);
    limpiar(rehacer);

    return 0;
}