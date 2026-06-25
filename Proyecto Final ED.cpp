#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
// Librería para detectar las teclas en caliente (Windows)
#include <conio.h> 
using namespace std;

// Estructura para los datos del reactivo
struct Reactivo {
    string pregunta;
    string op1, op2, op3, op4;
    string correcta;
    int puntos;
};

// Nodo de la lista doblemente enlazada
struct Nodo {
    Reactivo dato;
    Nodo* ant;
    Nodo* sig;
    
    Nodo(Reactivo r) {
        dato = r;
        ant = nullptr;
        sig = nullptr;
    }
};

// Clase que administra la lista doblemente enlazada y los archivos
class ExamenManager {
private:
    Nodo* inicio;
    Nodo* fin;
    Nodo* actual;
public:
    ExamenManager() {
        inicio = nullptr;
        fin = nullptr;
        actual = nullptr;
    }
    ~ExamenManager() {
        vaciarLista();
    }
    Nodo* getActual() { return actual; }
    Nodo* getInicio() { return inicio; }
    void setActual(Nodo* nodo) { actual = nodo; }
    void vaciarLista() {
        Nodo* aux = inicio;
        while (aux != nullptr) {
            Nodo* aBorrar = aux;
            aux = aux->sig;
            delete aBorrar;
        }
        inicio = nullptr;
        fin = nullptr;
        actual = nullptr;
    }
    void insertarAlFinal(Reactivo r) {
        Nodo* nuevo = new Nodo(r);
        if (inicio == nullptr) {
            inicio = nuevo;
            fin = nuevo;
        } else {
            fin->sig = nuevo;
            nuevo->ant = fin;
            fin = nuevo;
        }
    }
    bool cargarDesdeArchivo(string nombreArchivo) {
        vaciarLista();
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) return false;
        string linea;
        Reactivo r;
        while (getline(archivo, linea)) {
            if (linea.rfind(":p;", 0) == 0) r.pregunta = linea.substr(3);
            else if (linea.rfind(":op1;", 0) == 0) r.op1 = linea.substr(5);
            else if (linea.rfind(":op2;", 0) == 0) r.op2 = linea.substr(5);
            else if (linea.rfind(":op3;", 0) == 0) r.op3 = linea.substr(5);
            else if (linea.rfind(":op4;", 0) == 0) r.op4 = linea.substr(5);
            else if (linea.rfind(":r;", 0) == 0) r.correcta = linea.substr(3);
            else if (!linea.empty() && linea.back() == '.') {
                r.puntos = atoi(linea.c_str());
                insertarAlFinal(r);
            }
        }
        archivo.close();
        actual = inicio;
        return true;
    }
    void guardarEnArchivo(string nombreArchivo) {
        ofstream archivo(nombreArchivo);
        if (!archivo.is_open()) return;
        Nodo* aux = inicio;
        while (aux != nullptr) {
            archivo << ":p;" << aux->dato.pregunta << "\n";
            archivo << ":op1;" << aux->dato.op1 << "\n";
            archivo << ":op2;" << aux->dato.op2 << "\n";
            archivo << ":op3;" << aux->dato.op3 << "\n";
            archivo << ":op4;" << aux->dato.op4 << "\n";
            archivo << ":r;" << aux->dato.correcta << "\n";
            archivo << aux->dato.puntos << ".\n";
            aux = aux->sig;
        }
        archivo.close();
    }
};

// --- INTERFAZ DE USUARIO Y NAVEGACIÓN ---
void mostrarReactivoEdicion(Nodo* nodo) {
    cout << "Pregunta: " << nodo->dato.pregunta << "\n";
    cout << "  :op1; " << nodo->dato.op1 << "\n";
    cout << "  :op2; " << nodo->dato.op2 << "\n";
    cout << "  :op3; " << nodo->dato.op3 << "\n";
    cout << "  :op4; " << nodo->dato.op4 << "\n";
    cout << "Correcta: " << nodo->dato.correcta << " | Puntos: " << nodo->dato.puntos << "\n\n";
}

void menuEditar(ExamenManager& manager, string archivo) {
    if (manager.getInicio() == nullptr) {
        Reactivo vacio = {"Nueva Pregunta Base", "Opcion A", "Opcion B", "Opcion C", "Opcion D", "op1", 1};
        manager.insertarAlFinal(vacio);
        manager.setActual(manager.getInicio());
    }
    int tecla;
    do {
        system("cls");
        cout << "=== EDITOR DE REACTIVOS (LISTA DOBLE) ===\n";
        cout << "Use [Flecha Izquierda] o [Flecha Derecha] para desplazarse\n\n";
        mostrarReactivoEdicion(manager.getActual());
        cout << "[E] Editar actual  |  [A] Añadir nuevo reactivo al final  |  [S] Guardar y Salir\n";
        
        tecla = _getch();

        // Detectar caracteres extendidos (como las flechas del teclado)
        if (tecla == 0 || tecla == 224) {
            tecla = _getch();
            if (tecla == 75) { // Flecha Izquierda
                if (manager.getActual()->ant != nullptr) 
                    manager.setActual(manager.getActual()->ant);
            }
            else if (tecla == 77) { // Flecha Derecha
                if (manager.getActual()->sig != nullptr) 
                    manager.setActual(manager.getActual()->sig);
            }
        } else {
            tecla = tolower(tecla);
            if (tecla == 'e') {
                Nodo* act = manager.getActual();
                cout << "\n--- Editando campos ---\n";
                cout << "Pregunta: "; cin.ignore(); getline(cin, act->dato.pregunta);
                cout << "Op1: "; getline(cin, act->dato.op1);
                cout << "Op2: "; getline(cin, act->dato.op2);
                cout << "Op3: "; getline(cin, act->dato.op3);
                cout << "Op4: "; getline(cin, act->dato.op4);
                cout << "Correcta (op1, op2, op3, op4): "; cin >> act->dato.correcta;
                cout << "Puntos: "; cin >> act->dato.puntos;
            }
            else if (tecla == 'a') {
                Reactivo nuevo = {"Nueva Pregunta", "Op1", "Op2", "Op3", "Op4", "op1", 1};
                manager.insertarAlFinal(nuevo);
                cout << "\n¡Reactivo agregado al final de la lista doble!\n";
                _getch();
            }
        }
    } while (tecla != 's');
    manager.guardarEnArchivo(archivo);
}

void aplicarExamen(ExamenManager& manager) {
    if (manager.getInicio() == nullptr) {
        cout << "Error: No hay un examen cargado o el archivo esta vacio.\n";
        _getch();
        return;
    }
    // Estructuras dinámicas temporales para almacenar las respuestas del usuario
    Nodo* aux = manager.getInicio();
    int totalPreguntas = 0;
    int puntosMaximos = 0;
    while (aux != nullptr) {
        totalPreguntas++;
        puntosMaximos += aux->dato.puntos;
        aux = aux->sig;
    }
    // Arreglo dinámico para guardar qué respondió en cada nodo
    string* respuestasUsuario = new string[totalPreguntas];
    for(int i = 0; i < totalPreguntas; i++) respuestasUsuario[i] = "";
    manager.setActual(manager.getInicio());
    int indiceActual = 0;
    int tecla;
    do {
        system("cls");
        cout << "=== APLICACION DE EVALUACION ===\n";
        cout << "Navegacion: [<-] Anterior  |  [->] Siguiente\n";
        cout << "Progreso: Pregunta " << (indiceActual + 1) << " de " << totalPreguntas << "\n\n";
        Nodo* act = manager.getActual();
        cout << ">> " << act->dato.pregunta << "\n\n";
        cout << "  op1) " << act->dato.op1 << "\n";
        cout << "  op2) " << act->dato.op2 << "\n";
        cout << "  op3) " << act->dato.op3 << "\n";
        cout << "  op4) " << act->dato.op4 << "\n\n";
        cout << "Tu respuesta guardada: " << (respuestasUsuario[indiceActual].empty() ? "Ninguna" : respuestasUsuario[indiceActual]) << "\n";
        cout << "---------------------------------------------------\n";
        cout << "[R] Responder/Cambiar Respuesta  |  [F] Finalizar Prueba\n";
        tecla = _getch();
        if (tecla == 0 || tecla == 224) {
            tecla = _getch();
            if (tecla == 75 && act->ant != nullptr) { // Flecha Izquierda
                manager.setActual(act->ant);
                indiceActual--;
            }
            else if (tecla == 77 && act->sig != nullptr) { // Flecha Derecha
                manager.setActual(act->sig);
                indiceActual++;
            }
        } else {
            tecla = tolower(tecla);
            if (tecla == 'r') {
                cout << "\nIngrese la opcion (op1, op2, op3, op4): ";
                cin >> respuestasUsuario[indiceActual];
            }
        }
    } while (tecla != 'f');
    // --- CALCULAR RESULTADOS ---
    int puntosObtenidos = 0;
    aux = manager.getInicio();
    int i = 0;
    while (aux != nullptr) {
        if (respuestasUsuario[i] == aux->dato.correcta) {
            puntosObtenidos += aux->dato.puntos;
        }
        aux = aux->sig;
        i++;
    }
    system("cls");
    cout << "==========================================\n";
    cout << "             REPORTE DE QUIZ              \n";
    cout << "==========================================\n\n";
    cout << " Puntos Logrados: " << puntosObtenidos << " pts.\n";
    cout << " Total Considerado: " << puntosMaximos << " pts.\n\n";
    cout << " Porcentaje de Acierto: " << ((float)puntosObtenidos / puntosMaximos) * 100 << "%\n";
    cout << "==========================================\n";
    cout << "Presione cualquier tecla para regresar al menu principal...";
    _getch();
    delete[] respuestasUsuario;
}

int main() {
    ExamenManager manager;
    string archivoDestino = "examen.txt";
    int opcion;
    do {
        system("cls");
        cout << "=================================\n";
        cout << "        MENU DE EXAMENES         \n";
        cout << "=================================\n";
        cout << "1. Generar un examen\n";
        cout << "2. Modificar un examen\n";
        cout << "3. Aplicar un examen\n";
        cout << "4. Salir\n";
        cout << "---------------------------------\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        switch (opcion) {
            case 1:
                manager.vaciarLista(); // Generar implica empezar de cero
                menuEditar(manager, archivoDestino);
                break;
            case 2:
                manager.cargarDesdeArchivo(archivoDestino);
                menuEditar(manager, archivoDestino);
                break;
            case 3:
                manager.cargarDesdeArchivo(archivoDestino);
                aplicarExamen(manager);
                break;
            case 4:
                cout << "\nFinalizando ejecucion del programa.\n";
                break;
            default:
                cout << "\nOpcion no valida.\n";
                _getch();
        }
    } while (opcion != 4);
    return 0;
}
