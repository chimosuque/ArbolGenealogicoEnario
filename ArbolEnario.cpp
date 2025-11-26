#include <iostream>
using namespace std;

// ------------------------------
// ESTRUCTURA DEL NODO
// ------------------------------
struct Nodo {
    string nombre;
    Nodo* primerHijo;
    Nodo* siguienteHermano;
};

// Crear un nuevo nodo
Nodo* crearNodo(string nombre) {
    Nodo* nuevo = new Nodo();
    nuevo->nombre = nombre;
    nuevo->primerHijo = NULL;
    nuevo->siguienteHermano = NULL;
    return nuevo;
}

// ------------------------------
// AGREGAR UN HIJO A UN PADRE
// ------------------------------
void agregarHijo(Nodo* padre, string nombreHijo) {
    if (padre == NULL) {
        cout << "No existe el padre.\n";
        return;
    }

    Nodo* hijo = crearNodo(nombreHijo);

    if (padre->primerHijo == NULL) {
        padre->primerHijo = hijo;
    } else {
        Nodo* aux = padre->primerHijo;
        while (aux->siguienteHermano != NULL) {
            aux = aux->siguienteHermano;
        }
        aux->siguienteHermano = hijo;
    }

    cout << "Hijo agregado correctamente.\n";
}

// ------------------------------
// MOSTRAR ÁRBOL EN PREORDEN
// ------------------------------
void mostrarArbol(Nodo* raiz, int nivel = 0) {
    if (raiz == NULL)
        return;

    for (int i = 0; i < nivel; i++)
        cout << "  ";

    cout << "- " << raiz->nombre << endl;

    Nodo* aux = raiz->primerHijo;
    while (aux != NULL) {
        mostrarArbol(aux, nivel + 1);
        aux = aux->siguienteHermano;
    }
}

// ------------------------------
// BUSCAR NODO POR NOMBRE
// ------------------------------
Nodo* buscar(Nodo* raiz, string nombre) {
    if (raiz == NULL)
        return NULL;

    if (raiz->nombre == nombre)
        return raiz;

    Nodo* hijo = raiz->primerHijo;
    while (hijo != NULL) {
        Nodo* encontrado = buscar(hijo, nombre);
        if (encontrado != NULL)
            return encontrado;
        hijo = hijo->siguienteHermano;
    }

    return NULL;
}

// ------------------------------
// ELIMINAR NODO (Y SU SUBÁRBOL)
// ------------------------------
bool eliminar(Nodo* padre, string nombre) {
    if (padre == NULL)
        return false;

    Nodo* actual = padre->primerHijo;
    Nodo* anterior = NULL;

    while (actual != NULL) {

        if (actual->nombre == nombre) {

            if (anterior == NULL)
                padre->primerHijo = actual->siguienteHermano;
            else
                anterior->siguienteHermano = actual->siguienteHermano;

            delete actual;
            return true;
        }

        anterior = actual;
        actual = actual->siguienteHermano;
    }

    // Buscar recursivamente
    Nodo* hijo = padre->primerHijo;
    while (hijo != NULL) {
        if (eliminar(hijo, nombre))
            return true;
        hijo = hijo->siguienteHermano;
    }

    return false;
}

// ------------------------------
// PROGRAMA PRINCIPAL
// ------------------------------
int main() {
    setlocale(LC_ALL, "");  // Permite tildes y ñ

    Nodo* raiz = NULL;
    int opcion;
    string padre, hijo, nombre;

    while (true) {
        cout << "\nÁRBOL N-ARIO - MENÚ\n";
        cout << "1. Crear raíz\n";
        cout << "2. Agregar miembro\n";
        cout << "3. Mostrar árbol genealógico\n";
        cout << "4. Eliminar miembro\n";
        cout << "5. Salir\n";
        cout << "Opción: ";
        cin >> opcion;

        if (opcion == 1) {
            cout << "Ingrese el nombre del miembro raíz: ";
            cin >> nombre;
            raiz = crearNodo(nombre);
            cout << "Raíz creada.\n";
        }

        if (opcion == 2) {
            cout << "Ingrese el nombre del padre: ";
            cin >> padre;
            Nodo* p = buscar(raiz, padre);

            if (p == NULL) {
                cout << "Padre no encontrado.\n";
            } else {
                cout << "Nombre del hijo: ";
                cin >> hijo;
                agregarHijo(p, hijo);
            }
        }

        if (opcion == 3) {
            if (raiz == NULL)
                cout << "Árbol vacío.\n";
            else
                mostrarArbol(raiz);
        }

        if (opcion == 4) {
            cout << "Ingrese el nombre a eliminar: ";
            cin >> nombre;
            if (raiz->nombre == nombre) {
                cout << "No puedes eliminar la raíz.\n";
            } else {
                if (eliminar(raiz, nombre))
                    cout << "Eliminado correctamente.\n";
                else
                    cout << "No encontrado.\n";
            }
        }

        if (opcion == 5)
            break;
    }

    return 0;
}

