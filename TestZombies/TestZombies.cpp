#include <iostream>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <climits>
#include <fstream>
#include <sstream>

using namespace std;

// ============================================================
//  ESTRUCTURAS DE DATOS
// ============================================================
struct nodo {
    char nombre;
    struct nodo* sgte;
    struct arista* ady;
    bool esZonaRoja;
};

struct arista {
    struct nodo* destino;
    int           peso;
    struct arista* sgte;
};

typedef struct nodo* Tnodo;
typedef struct arista* Tarista;

// ============================================================
//  VARIABLES GLOBALES
// ============================================================
Tnodo p = NULL;
string archivoActual = "progra_villa.txt";   // archivo en uso

// ============================================================
//  DECLARACION DE FUNCIONES
// ============================================================
// Menu y arranque
void menu();

// Gestion de archivos
void cargarGrafo(string nombreArchivo);
void guardarGrafo();
void limpiarGrafo();
void gestionarGrafos();

// CRUD del grafo
void insertar_nodo();
void insertar_arista();
void eliminar_nodo();
void eliminar_arista();
void mostrar_grafo();
void mostrar_aristas();

// Algoritmos clasicos
void recorre_grafo_en_amplitud();
void recorre_grafo_en_profundidad();
void dijkstra();
void warshall();
void floyd();

// Misiones zombies
void buscarSuministrosBFS();
void esRutaSeguraDFS();
void verificarConectividad();
void rutaMenosZombiesDijkstra();

// Utilidades
Tnodo buscarNodo(char nombre);
void  mostrarAyuda();

// ============================================================
//  FUNCION PRINCIPAL
// ============================================================
int main() {
    p = NULL;
    int op;
    system("color 0b");

    // Al iniciar, carga el archivo que estaba en uso
    cargarGrafo(archivoActual);

    do {
        menu();
        cin >> op;
        switch (op) {
        case  1: insertar_nodo();             break;
        case  2: insertar_arista();            break;
        case  3: eliminar_nodo();              break;
        case  4: eliminar_arista();            break;
        case  5: mostrar_grafo();              break;
        case  6: mostrar_aristas();            break;
        case  7: recorre_grafo_en_amplitud();  break;
        case  8: recorre_grafo_en_profundidad(); break;
        case  9: dijkstra();                   break;
        case 10: warshall();                   break;
        case 11: floyd();                      break;
        case 12: buscarSuministrosBFS();       break;
        case 13: esRutaSeguraDFS();            break;
        case 14: verificarConectividad();      break;
        case 15: rutaMenosZombiesDijkstra();   break;
        case 16: mostrarAyuda();               break;
        case 17: gestionarGrafos();            break;
        case  0:
            // Guarda automaticamente antes de salir
            cout << "\nGuardando grafo en '" << archivoActual << "'..." << endl;
            guardarGrafo();
            cout << "GRAFO GUARDADO. SALIENDO...!!!" << endl;
            break;
        default: cout << "OPCION NO VALIDA...!!!"; break;
        }
        if (op != 0) {
            cout << endl << endl;
            system("pause");
            system("cls");
        }
    } while (op != 0);

    return 0;
}

// ============================================================
//  MENU
// ============================================================
void menu() {
    cout << "\n\t=== PROGRA-VILLA VS ZOMBIES ===";
    cout << "\n\t    Grafo actual: [" << archivoActual << "]\n\n";
    cout << " --- GESTION DE GRAFO ---" << endl;
    cout << " 1. INSERTAR UN NODO" << endl;
    cout << " 2. INSERTAR UNA ARISTA" << endl;
    cout << " 3. ELIMINAR UN NODO" << endl;
    cout << " 4. ELIMINAR UNA ARISTA" << endl;
    cout << " 5. MOSTRAR GRAFO" << endl;
    cout << " 6. MOSTRAR ARISTAS DE UN NODO" << endl;
    cout << "\n --- ALGORITMOS CLASICOS ---" << endl;
    cout << " 7. RECORRER EN AMPLITUD  (BFS)" << endl;
    cout << " 8. RECORRER EN PROFUNDIDAD (DFS)" << endl;
    cout << " 9. DIJKSTRA" << endl;
    cout << "10. WARSHALL (CIERRE TRANSITIVO)" << endl;
    cout << "11. FLOYD" << endl;
    cout << "\n --- MISIONES ZOMBIES ---" << endl;
    cout << "12. BUSCAR SUMINISTROS  (BFS)" << endl;
    cout << "13. RUTA DE RESCATE     (DFS)" << endl;
    cout << "14. VERIFICAR CONECTIVIDAD" << endl;
    cout << "15. RUTA MENOS ZOMBIES  (DIJKSTRA)" << endl;
    cout << "16. AYUDA DEL MAPA" << endl;
    cout << "\n --- ARCHIVOS ---" << endl;
    cout << "17. GESTIONAR GRAFOS (nuevo/cargar/guardar)" << endl;
    cout << " 0. SALIR  (guarda automaticamente)" << endl;
    cout << "\n INGRESE OPCION: ";
}

// ============================================================
//  GUARDAR GRAFO EN ARCHIVO
//  Usa el mismo formato que se lee: N nodos, luego M aristas
// ============================================================
void guardarGrafo() {
    ofstream archivo(archivoActual);
    if (!archivo.is_open()) {
        cout << "ERROR: No se pudo abrir '" << archivoActual << "' para guardar." << endl;
        return;
    }

    // Contar nodos y aristas
    int numNodos = 0, numAristas = 0;
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        numNodos++;
        for (Tarista ar = ptr->ady; ar != NULL; ar = ar->sgte)
            numAristas++;
    }

    // Escribir nodos
    archivo << numNodos << "\n";
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte)
        archivo << ptr->nombre << " " << (ptr->esZonaRoja ? 1 : 0) << "\n";

    // Escribir aristas
    archivo << numAristas << "\n";
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte)
        for (Tarista ar = ptr->ady; ar != NULL; ar = ar->sgte)
            archivo << ptr->nombre << " "
            << ar->destino->nombre << " "
            << ar->peso << "\n";

    archivo.close();
    cout << "Grafo guardado correctamente en '" << archivoActual << "'." << endl;
}

// ============================================================
//  LIBERAR TODA LA MEMORIA DEL GRAFO ACTUAL
// ============================================================
void limpiarGrafo() {
    Tnodo ptr = p;
    while (ptr != NULL) {
        // Liberar lista de aristas del nodo
        Tarista ar = ptr->ady;
        while (ar != NULL) {
            Tarista temp = ar;
            ar = ar->sgte;
            delete temp;
        }
        Tnodo temp = ptr;
        ptr = ptr->sgte;
        delete temp;
    }
    p = NULL;
}

// ============================================================
//  CARGAR GRAFO DESDE ARCHIVO
// ============================================================
void cargarGrafo(string nombreArchivo) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cout << "Archivo '" << nombreArchivo << "' no encontrado." << endl;
        cout << "Se inicia con grafo vacio. Usa opciones 1 y 2 para crearlo." << endl;
        return;
    }

    string linea;
    int numNodos, numAristas;

    // Leer nodos
    getline(archivo, linea);
    numNodos = stoi(linea);
    for (int i = 0; i < numNodos; i++) {
        getline(archivo, linea);
        stringstream ss(linea);
        char nombre; int esRojo;
        ss >> nombre >> esRojo;

        Tnodo nuevo = new struct nodo;
        nuevo->nombre = nombre;
        nuevo->sgte = NULL;
        nuevo->ady = NULL;
        nuevo->esZonaRoja = (esRojo == 1);

        if (p == NULL) {
            p = nuevo;
        }
        else {
            Tnodo t = p;
            while (t->sgte != NULL) t = t->sgte;
            t->sgte = nuevo;
        }
    }

    // Leer aristas
    getline(archivo, linea);
    numAristas = stoi(linea);
    for (int i = 0; i < numAristas; i++) {
        getline(archivo, linea);
        stringstream ss(linea);
        char ini, fin; int peso;
        ss >> ini >> fin >> peso;

        Tnodo aux = buscarNodo(ini);
        Tnodo aux2 = buscarNodo(fin);
        if (aux != NULL && aux2 != NULL) {
            Tarista nuevo = new struct arista;
            nuevo->sgte = NULL;
            nuevo->destino = aux2;
            nuevo->peso = peso;

            if (aux->ady == NULL) {
                aux->ady = nuevo;
            }
            else {
                Tarista q = aux->ady;
                while (q->sgte != NULL) q = q->sgte;
                q->sgte = nuevo;
            }
        }
    }

    archivo.close();
    cout << "\n=== GRAFO CARGADO: " << nombreArchivo << " ===" << endl;
    cout << "Nodos: " << numNodos << "  |  Aristas: " << numAristas << endl;
    cout << "=========================================\n" << endl;
}

// ============================================================
//  GESTIONAR GRAFOS  (nuevo / cargar / guardar manual)
// ============================================================
void gestionarGrafos() {
    int op;
    cout << "\n=== GESTION DE GRAFOS ===" << endl;
    cout << "Grafo en uso: [" << archivoActual << "]" << endl;
    cout << "\n1. Guardar grafo actual ahora" << endl;
    cout << "2. Crear un grafo nuevo (guarda el actual primero)" << endl;
    cout << "3. Cargar un grafo existente (guarda el actual primero)" << endl;
    cout << "0. Volver al menu" << endl;
    cout << "\nOPCION: ";
    cin >> op;

    if (op == 1) {
        // Solo guardar
        guardarGrafo();

    }
    else if (op == 2) {
        // Guardar el actual y empezar uno en blanco
        cout << "\nGuardando grafo actual antes de crear uno nuevo..." << endl;
        guardarGrafo();

        string nuevoArchivo;
        cout << "Nombre del nuevo grafo (ej: ciudad2.txt): ";
        cin >> nuevoArchivo;

        limpiarGrafo();               // libera memoria
        archivoActual = nuevoArchivo; // cambia el archivo de trabajo
        cout << "Nuevo grafo vacio creado: [" << archivoActual << "]" << endl;
        cout << "Usa opciones 1 y 2 del menu para agregar nodos y aristas." << endl;

    }
    else if (op == 3) {
        // Guardar el actual y cargar otro
        cout << "\nGuardando grafo actual antes de cargar otro..." << endl;
        guardarGrafo();

        string otroArchivo;
        cout << "Nombre del archivo a cargar (ej: otro_mapa.txt): ";
        cin >> otroArchivo;

        limpiarGrafo();
        archivoActual = otroArchivo;
        cargarGrafo(archivoActual);

    }
    else if (op != 0) {
        cout << "Opcion no valida." << endl;
    }
}

// ============================================================
//  UTILIDADES
// ============================================================
Tnodo buscarNodo(char nombre) {
    Tnodo aux = p;
    while (aux != NULL && aux->nombre != nombre)
        aux = aux->sgte;
    return aux;
}

// ============================================================
//  MOSTRAR GRAFO
// ============================================================
void mostrar_grafo() {
    if (p == NULL) { cout << "GRAFO VACIO...!!!!"; return; }

    cout << "\nNODO | ZONA ROJA | LISTA DE ADYACENCIA (PELIGRO)" << endl;
    cout << "-----|-----------|--------------------------------" << endl;
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        cout << "  " << ptr->nombre << "  |     "
            << (ptr->esZonaRoja ? "SI" : "NO") << "     |";
        if (ptr->ady != NULL) {
            for (Tarista ar = ptr->ady; ar != NULL; ar = ar->sgte)
                cout << " ->" << ar->destino->nombre << "(" << ar->peso << ")";
        }
        else {
            cout << " (sin aristas)";
        }
        cout << endl;
    }
}

// ============================================================
//  CRUD
// ============================================================
void insertar_nodo() {
    Tnodo nuevo = new struct nodo;
    cout << "INGRESE NOMBRE DEL NODO: ";
    cin >> nuevo->nombre;
    int rojo;
    cout << "ES ZONA ROJA? (1=SI / 0=NO): ";
    cin >> rojo;
    nuevo->esZonaRoja = (rojo == 1);
    nuevo->sgte = NULL;
    nuevo->ady = NULL;

    if (p == NULL) {
        p = nuevo;
    }
    else {
        Tnodo t = p;
        while (t->sgte != NULL) t = t->sgte;
        t->sgte = nuevo;
    }
    cout << "NODO INGRESADO...!!!" << endl;
}

void insertar_arista() {
    if (p == NULL) { cout << "GRAFO VACIO...!!!!" << endl; return; }

    char ini, fin; int peso;
    cout << "INGRESE NODO DE INICIO: ";         cin >> ini;
    cout << "INGRESE NODO FINAL: ";             cin >> fin;
    cout << "INGRESE PELIGRO (num. zombies): "; cin >> peso;

    Tnodo aux = buscarNodo(ini);
    Tnodo aux2 = buscarNodo(fin);
    if (aux == NULL || aux2 == NULL) {
        cout << "NODO ORIGEN O DESTINO NO EXISTE" << endl;
        return;
    }

    Tarista nuevo = new struct arista;
    nuevo->sgte = NULL;
    nuevo->destino = aux2;
    nuevo->peso = peso;

    if (aux->ady == NULL) {
        aux->ady = nuevo;
    }
    else {
        Tarista q = aux->ady;
        while (q->sgte != NULL) q = q->sgte;
        q->sgte = nuevo;
    }
    cout << "ARISTA AGREGADA...!!!!" << endl;
}

void eliminar_nodo() {
    char var;
    cout << "INGRESE NOMBRE DEL NODO A ELIMINAR: ";
    cin >> var;

    Tnodo aux = p, ant = NULL;
    while (aux != NULL && aux->nombre != var) { ant = aux; aux = aux->sgte; }
    if (aux == NULL) { cout << "NODO NO ENCONTRADO" << endl; return; }

    // Liberar aristas del nodo
    Tarista ar = aux->ady;
    while (ar != NULL) { Tarista temp = ar; ar = ar->sgte; delete temp; }

    if (ant == NULL) p = aux->sgte;
    else ant->sgte = aux->sgte;
    delete aux;
    cout << "NODO ELIMINADO...!!!!" << endl;
}

void eliminar_arista() {
    char ini, fin;
    cout << "INGRESE NODO ORIGEN: ";  cin >> ini;
    cout << "INGRESE NODO DESTINO: "; cin >> fin;

    Tnodo origen = buscarNodo(ini);
    Tnodo destino = buscarNodo(fin);
    if (origen == NULL || destino == NULL) {
        cout << "NODO NO ENCONTRADO" << endl; return;
    }

    Tarista ar = origen->ady, ant = NULL;
    while (ar != NULL && ar->destino != destino) { ant = ar; ar = ar->sgte; }
    if (ar == NULL) { cout << "ARISTA NO ENCONTRADA" << endl; return; }

    if (ant == NULL) origen->ady = ar->sgte;
    else ant->sgte = ar->sgte;
    delete ar;
    cout << "ARISTA ELIMINADA...!!!!" << endl;
}

void mostrar_aristas() {
    char var;
    cout << "INGRESE NODO: "; cin >> var;
    Tnodo aux = buscarNodo(var);
    if (aux == NULL) { cout << "NODO NO ENCONTRADO" << endl; return; }
    if (aux->ady == NULL) { cout << "EL NODO NO TIENE ARISTAS" << endl; return; }

    cout << "Aristas desde " << var << ": ";
    for (Tarista ar = aux->ady; ar != NULL; ar = ar->sgte)
        cout << "->" << ar->destino->nombre << "(" << ar->peso << ") ";
    cout << endl;
}

// ============================================================
//  BFS Y DFS CLASICOS
// ============================================================
void recorre_grafo_en_amplitud() {
    if (p == NULL) { cout << "Grafo vacio" << endl; return; }

    queue<Tnodo> cola;
    unordered_map<char, bool> visitados;
    cola.push(p);
    visitados[p->nombre] = true;
    cout << "BFS: ";

    while (!cola.empty()) {
        Tnodo actual = cola.front(); cola.pop();
        cout << actual->nombre << " ";
        for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte)
            if (!visitados[ar->destino->nombre]) {
                visitados[ar->destino->nombre] = true;
                cola.push(ar->destino);
            }
    }
    cout << endl;
}

void recorre_grafo_en_profundidad() {
    if (p == NULL) { cout << "Grafo vacio" << endl; return; }

    stack<Tnodo> pila;
    unordered_map<char, bool> visitados;
    pila.push(p);
    visitados[p->nombre] = true;
    cout << "DFS: ";

    while (!pila.empty()) {
        Tnodo actual = pila.top(); pila.pop();
        cout << actual->nombre << " ";
        for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte)
            if (!visitados[ar->destino->nombre]) {
                visitados[ar->destino->nombre] = true;
                pila.push(ar->destino);
            }
    }
    cout << endl;
}

// ============================================================
//  DIJKSTRA
//  Encuentra la ruta de MENOR COSTO (menos zombies) desde
//  un nodo origen a un nodo destino.
//
//  Idea:
//    - Arranca con distancia 0 al origen y "infinito" a los demas.
//    - Cada iteracion elige el nodo no visitado con menor distancia
//      conocida (nodo u) y "relaja" sus vecinos:
//      si dist[u] + peso(u,v) < dist[v], actualizo dist[v].
//    - El nodo "siguiente" del que vino v se guarda en predecesor[v]
//      para reconstruir el camino al final.
// ============================================================
void rutaMenosZombiesDijkstra() {
    if (p == NULL) { cout << "El grafo esta vacio!" << endl; return; }

    char inicio, fin;
    cout << "\nINGRESE NODO DE PARTIDA: "; cin >> inicio;
    cout << "INGRESE NODO DE DESTINO: ";  cin >> fin;

    if (buscarNodo(inicio) == NULL || buscarNodo(fin) == NULL) {
        cout << "NODO NO EXISTE" << endl; return;
    }

    unordered_map<char, int>  distancias;
    unordered_map<char, char> predecesor;
    unordered_map<char, bool> visitado;

    // Inicializar: todas las distancias en infinito
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        distancias[ptr->nombre] = INT_MAX;
        visitado[ptr->nombre] = false;
    }
    distancias[inicio] = 0;    // la distancia al origen es 0

    for (int i = 0; i < (int)distancias.size(); i++) {

        // Paso 1: elegir el nodo no visitado con menor distancia
        char u = '\0';
        int minDist = INT_MAX;
        for (auto& par : distancias)
            if (!visitado[par.first] && par.second < minDist) {
                minDist = par.second;
                u = par.first;
            }

        if (u == '\0' || minDist == INT_MAX) break; // sin mas nodos alcanzables
        visitado[u] = true;

        // Paso 2: relajar vecinos de u
        Tnodo actual = buscarNodo(u);
        for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte) {
            char v = ar->destino->nombre;
            int  w = ar->peso;
            if (!visitado[v] && distancias[u] + w < distancias[v]) {
                distancias[v] = distancias[u] + w;
                predecesor[v] = u;
            }
        }
    }

    if (distancias[fin] == INT_MAX) {
        cout << "\nNO EXISTE RUTA ENTRE " << inicio << " Y " << fin << endl;
    }
    else {
        // Reconstruir camino siguiendo los predecesores hacia atras
        vector<char> camino;
        char actual = fin;
        while (actual != '\0') {
            camino.push_back(actual);
            actual = predecesor.count(actual) ? predecesor[actual] : '\0';
        }
        cout << "\n=== RUTA CON MENOS ZOMBIES (DIJKSTRA) ===" << endl;
        cout << "Ruta optima: ";
        for (int i = camino.size() - 1; i >= 0; i--) {
            cout << camino[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\nPeligro total: " << distancias[fin] << " zombies" << endl;
    }
}

void dijkstra() {
    // Redirige a la funcion zombie para no duplicar codigo
    rutaMenosZombiesDijkstra();
}

// ============================================================
//  WARSHALL  (Cierre Transitivo)
//  Responde: "desde el nodo i, ?puedo llegar al nodo j?"
//  No importa el peso, solo si existe ALGUN camino.
//
//  Idea:
//    - Se construye una matriz booleana alcanzable[i][j].
//    - Para cada nodo intermedio k: si i llega a k  Y  k llega a j,
//      entonces i puede llegar a j (aunque sea dando vuelta).
// ============================================================
void warshall() {
    if (p == NULL) { cout << "Grafo vacio" << endl; return; }

    // --- Paso 1: asignar un indice numerico a cada nodo ---
    vector<char> nodos;
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte)
        nodos.push_back(ptr->nombre);

    int n = nodos.size();
    unordered_map<char, int> idx;
    for (int i = 0; i < n; i++) idx[nodos[i]] = i;

    // --- Paso 2: llenar la matriz con aristas directas ---
    // alcanzable[i][j] = true si hay arista i->j  O  i == j
    vector<vector<bool>> alcanzable(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) alcanzable[i][i] = true;

    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        int i = idx[ptr->nombre];
        for (Tarista ar = ptr->ady; ar != NULL; ar = ar->sgte)
            alcanzable[i][idx[ar->destino->nombre]] = true;
    }

    // --- Paso 3: Warshall ---
    // k es el nodo "puente" que se habilita en cada pasada
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                // si puedo ir de i a k  Y  de k a j  =>  puedo ir de i a j
                if (alcanzable[i][k] && alcanzable[k][j])
                    alcanzable[i][j] = true;

    // --- Paso 4: mostrar resultado ---
    cout << "\n=== WARSHALL - CIERRE TRANSITIVO ===" << endl;
    cout << "1 = existe algun camino  |  0 = no existe camino\n" << endl;

    cout << "    ";
    for (int j = 0; j < n; j++) cout << "  " << nodos[j];
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << " " << nodos[i] << "  ";
        for (int j = 0; j < n; j++)
            cout << "  " << (alcanzable[i][j] ? "1" : "0");
        cout << endl;
    }

    // Alertas
    cout << "\n--- ALERTAS ---" << endl;
    bool ok = true;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && !alcanzable[i][j]) {
                cout << "  ! " << nodos[i] << " NO puede alcanzar a " << nodos[j] << endl;
                ok = false;
            }
    if (ok) cout << "  Todos los nodos son mutuamente alcanzables." << endl;
}

// ============================================================
//  FLOYD  (Caminos minimos entre todos los pares)
//  Dijkstra resuelve "un origen -> todos".
//  Floyd resuelve "todos -> todos" de una vez.
//
//  Idea:
//    - Matriz dist[i][j] = costo minimo conocido de i a j.
//    - Para cada nodo intermedio k: si ir por k cuesta menos,
//      actualizo dist[i][j] = dist[i][k] + dist[k][j].
//    - La matriz sig[i][j] guarda "cual es el primer paso
//      del camino optimo de i a j", para reconstruirlo.
//
//  Truco importante: usar INT_MAX/2 en lugar de INT_MAX para
//  evitar desbordamiento cuando se suman dos "infinitos".
// ============================================================
void floyd() {
    if (p == NULL) { cout << "Grafo vacio" << endl; return; }

    // --- Paso 1: asignar indices ---
    vector<char> nodos;
    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte)
        nodos.push_back(ptr->nombre);

    int n = nodos.size();
    unordered_map<char, int> idx;
    for (int i = 0; i < n; i++) idx[nodos[i]] = i;

    // --- Paso 2: matrices de distancias y de camino ---
    const int INF = INT_MAX / 2;   // mitad para no desbordar al sumar
    vector<vector<int>> dist(n, vector<int>(n, INF));
    vector<vector<int>> sig(n, vector<int>(n, -1));  // "siguiente nodo"

    for (int i = 0; i < n; i++) dist[i][i] = 0;

    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        int i = idx[ptr->nombre];
        for (Tarista ar = ptr->ady; ar != NULL; ar = ar->sgte) {
            int j = idx[ar->destino->nombre];
            if (ar->peso < dist[i][j]) {   // por si hay aristas duplicadas
                dist[i][j] = ar->peso;
                sig[i][j] = j;            // camino directo: el siguiente es j
            }
        }
    }

    // --- Paso 3: Floyd-Warshall ---
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                // Solo actualizar si ambos tramos tienen valor finito
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    int nuevoCosto = dist[i][k] + dist[k][j];
                    if (nuevoCosto < dist[i][j]) {
                        dist[i][j] = nuevoCosto;
                        sig[i][j] = sig[i][k];  // para ir a j, primero voy hacia k
                    }
                }

    // --- Paso 4: mostrar matriz de distancias minimas ---
    cout << "\n=== FLOYD - DISTANCIAS MINIMAS (todos los pares) ===" << endl;
    cout << "(INF = no existe camino)\n" << endl;

    cout << "      ";
    for (int j = 0; j < n; j++) cout << "  " << nodos[j] << "  ";
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << "  " << nodos[i] << "  ";
        for (int j = 0; j < n; j++) {
            if (dist[i][j] >= INF)
                cout << " INF ";
            else {
                // Alinear numeros de 1-2 digitos
                if (dist[i][j] < 10)  cout << "   " << dist[i][j] << " ";
                else                  cout << "  " << dist[i][j] << " ";
            }
        }
        cout << endl;
    }

    // --- Paso 5: consulta de camino especifico ---
    char desde, hasta;
    cout << "\nConsultar camino optimo entre dos nodos:" << endl;
    cout << "NODO ORIGEN:  "; cin >> desde;
    cout << "NODO DESTINO: "; cin >> hasta;

    if (idx.find(desde) == idx.end() || idx.find(hasta) == idx.end()) {
        cout << "Nodo no encontrado." << endl;
        return;
    }

    int ini = idx[desde], fin = idx[hasta];

    if (dist[ini][fin] >= INF) {
        cout << "\nNo existe camino de " << desde << " a " << hasta << endl;
        return;
    }

    // Reconstruir camino usando la matriz sig
    // Partimos desde ini y seguimos sig[actual][fin] hasta llegar a fin
    cout << "\n=== CAMINO OPTIMO (FLOYD) ===" << endl;
    cout << "Camino: ";
    int actual = ini;
    cout << nodos[actual];
    while (actual != fin) {
        actual = sig[actual][fin];
        cout << " -> " << nodos[actual];
    }
    cout << endl;
    cout << "Peligro acumulado: " << dist[ini][fin] << " zombies" << endl;
}

// ============================================================
//  MISIONES ZOMBIES
// ============================================================

// --- BFS: ruta con menor numero de calles (saltos) ---
void buscarSuministrosBFS() {
    if (p == NULL) { cout << "El grafo esta vacio!" << endl; return; }

    char refugio, hospital;
    cout << "\nINGRESE NODO REFUGIO INICIAL: ";  cin >> refugio;
    cout << "INGRESE NODO HOSPITAL OBJETIVO: "; cin >> hospital;

    Tnodo inicio = buscarNodo(refugio);
    Tnodo objetivo = buscarNodo(hospital);
    if (inicio == NULL || objetivo == NULL) {
        cout << "NODO NO EXISTE" << endl; return;
    }

    queue<Tnodo> cola;
    unordered_map<char, bool> visitados;
    unordered_map<char, char> predecesor;

    cola.push(inicio);
    visitados[inicio->nombre] = true;
    predecesor[inicio->nombre] = '\0';
    bool encontrado = false;

    while (!cola.empty() && !encontrado) {
        Tnodo actual = cola.front(); cola.pop();
        if (actual == objetivo) { encontrado = true; break; }
        for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte) {
            Tnodo vecino = ar->destino;
            if (!visitados[vecino->nombre]) {
                visitados[vecino->nombre] = true;
                predecesor[vecino->nombre] = actual->nombre;
                cola.push(vecino);
            }
        }
    }

    if (encontrado) {
        vector<char> camino;
        char actual = hospital;
        while (actual != '\0') {
            camino.push_back(actual);
            actual = predecesor[actual];
        }
        cout << "\n=== RUTA DE SUMINISTROS (BFS) ===" << endl;
        cout << "Ruta (menor numero de calles): ";
        for (int i = camino.size() - 1; i >= 0; i--) {
            cout << camino[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\nCalles a cruzar: " << camino.size() - 1 << endl;
    }
    else {
        cout << "NO EXISTE RUTA DE " << refugio << " A " << hospital << endl;
    }
}

// --- DFS: ruta evitando zonas rojas ---
void esRutaSeguraDFS() {
    if (p == NULL) { cout << "El grafo esta vacio!" << endl; return; }

    char norte, sur;
    cout << "\nINGRESE NODO ZONA NORTE: "; cin >> norte;
    cout << "INGRESE NODO ZONA SUR: ";    cin >> sur;

    Tnodo inicio = buscarNodo(norte);
    Tnodo destino = buscarNodo(sur);
    if (inicio == NULL || destino == NULL) {
        cout << "NODO NO EXISTE" << endl; return;
    }
    if (inicio->esZonaRoja) {
        cout << "LA ZONA NORTE ES ZONA ROJA! No se puede partir desde ahi." << endl; return;
    }

    stack<Tnodo> pila;
    unordered_map<char, bool> visitados;
    unordered_map<char, char> predecesor;

    pila.push(inicio);
    visitados[inicio->nombre] = true;
    predecesor[inicio->nombre] = '\0';
    bool encontrado = false;

    while (!pila.empty() && !encontrado) {
        Tnodo actual = pila.top(); pila.pop();
        if (actual == destino) { encontrado = true; break; }
        for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte) {
            Tnodo vecino = ar->destino;
            // Solo visitar si no fue visitado Y no es zona roja
            if (!visitados[vecino->nombre] && !vecino->esZonaRoja) {
                visitados[vecino->nombre] = true;
                predecesor[vecino->nombre] = actual->nombre;
                pila.push(vecino);
            }
        }
    }

    if (encontrado) {
        vector<char> camino;
        char actual = sur;
        while (actual != '\0') {
            camino.push_back(actual);
            actual = predecesor[actual];
        }
        cout << "\n=== RUTA DE RESCATE SEGURA (DFS) ===" << endl;
        cout << "Ruta evitando zonas rojas: ";
        for (int i = camino.size() - 1; i >= 0; i--) {
            cout << camino[i];
            if (i > 0) cout << " -> ";
        }
        cout << "\nCalles recorridas: " << camino.size() - 1 << endl;
    }
    else {
        cout << "NO EXISTE RUTA SEGURA ENTRE " << norte << " Y " << sur << endl;
        cout << "Las zonas rojas bloquean el paso." << endl;
    }
}

// --- Componentes conexas ---
void verificarConectividad() {
    if (p == NULL) { cout << "El grafo esta vacio!" << endl; return; }

    unordered_map<char, int> componente;
    int numComp = 0;

    for (Tnodo ptr = p; ptr != NULL; ptr = ptr->sgte) {
        if (componente.find(ptr->nombre) == componente.end()) {
            numComp++;
            queue<Tnodo> cola;
            cola.push(ptr);
            componente[ptr->nombre] = numComp;
            while (!cola.empty()) {
                Tnodo actual = cola.front(); cola.pop();
                for (Tarista ar = actual->ady; ar != NULL; ar = ar->sgte) {
                    Tnodo vecino = ar->destino;
                    if (componente.find(vecino->nombre) == componente.end()) {
                        componente[vecino->nombre] = numComp;
                        cola.push(vecino);
                    }
                }
            }
        }
    }

    cout << "\n=== ANALISIS DE CONECTIVIDAD ===" << endl;
    cout << "Componentes conexas encontradas: " << numComp << endl;
    if (numComp == 1) {
        cout << "OK: La ciudad esta completamente conectada." << endl;
    }
    else {
        cout << "ALERTA: La ciudad esta fragmentada en " << numComp << " partes!" << endl;
        for (int i = 1; i <= numComp; i++) {
            cout << "  Componente " << i << ": ";
            for (auto& par : componente)
                if (par.second == i) cout << par.first << " ";
            cout << endl;
        }
    }
}

// ============================================================
//  AYUDA
// ============================================================
void mostrarAyuda() {
    cout << "\n=== AYUDA DEL MAPA DE PROGRA-VILLA ===" << endl;
    cout << "\nNODOS:" << endl;
    cout << "  A - Refugio Inicial  (seguro)" << endl;
    cout << "  B - Supermercado     (seguro)" << endl;
    cout << "  C - ZONA ROJA        (*** EVITAR ***)" << endl;
    cout << "  D - Farmacia         (seguro)" << endl;
    cout << "  E - Estacion Policia (seguro)" << endl;
    cout << "  F - Centro Comercial (seguro)" << endl;
    cout << "  G - ZONA ROJA        (*** EVITAR ***)" << endl;
    cout << "  H - Hospital         (objetivo principal)" << endl;
    cout << "\nMISIONES SUGERIDAS:" << endl;
    cout << "  Opcion 12 (BFS)      A -> H  (menos calles)" << endl;
    cout << "  Opcion 13 (DFS)      A -> H  (evitar C y G)" << endl;
    cout << "  Opcion 15 (Dijkstra) A -> H  (menos zombies)" << endl;
    cout << "  Opcion 14            Verificar ciudad conectada" << endl;
    cout << "\nPESOS (zombies por calle):" << endl;
    cout << "  A->B:5  A->C:10  B->D:3   B->E:8  C->F:12" << endl;
    cout << "  D->E:2  D->G:15  E->F:4   E->H:6  F->H:3" << endl;
    cout << "  G->H:7  H->A:9" << endl;
    cout << "========================================\n" << endl;
}