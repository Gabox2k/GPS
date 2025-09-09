#include <iostream>
#include <vector>
#include <cstdlib> //funcion para rand
#include <ctime> //para time y que sea aleatorio
#include <cmath> // para calcular el abs

using namespace std;

/* g= costo del nodo , h= heuristica y f = g+h */

struct Nodo {
    int x, y;
    int g, h, f;

    Nodo(int x = 0, int y = 0, int g = 0, int h = 0)
        : x(x), y(y), g(g), h(h), f(g + h) {}
};

int filas, columnas;
vector<vector<char>> mapa;
vector<vector<int>> visitado;
vector<vector<Nodo>> padre;

//Distancia Manhattan
int heuristica(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

// Costo del terreno
int terreno(char tipo) {
    switch (tipo) {
        case '.': return 1; // Es facil pasar 
        case 'A': return 3; // Es difici pasar
        case '#': return 999; // Es imposible pasar
        case 'E':
        case 'S': return 1;
        default: return 1;
    }
}

// Validacion dentro del mapa
bool valido(int x, int y) {
    return x >= 0 && y >= 0 && x < filas && y < columnas;
}

// Algoritmo A*
void caminocorto(int sx, int sy, int gx, int gy) {
    //Nodos que se deben explorar
    vector<Nodo> abierta;
    abierta.push_back(Nodo(sx, sy, 0, heuristica(sx, sy, gx, gy)));
    padre[sx][sy] = Nodo(-1, -1, 0, 0);

    //Busca el nodo mas prometedor 
    while (!abierta.empty()) {
        int mejor = 0;
        for (size_t i = 1; i < abierta.size(); ++i) {
            if (abierta[i].f < abierta[mejor].f)
                mejor = i;
        }

        //Guarda el nodo mas prometedor
        Nodo actual = abierta[mejor];
        abierta.erase(abierta.begin() + mejor);

        if (actual.x == gx && actual.y == gy) {
            cout << "\nCamino encontrado\n";
            return;
        }
        
        visitado[actual.x][actual.y] = 1;

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        //Recorre las dirrecciones 
        for (int i = 0; i < 4; ++i) {
            int nuevoX = actual.x + dx[i];
            int nuevoY = actual.y + dy[i];

            if (!valido(nuevoX, nuevoY) || mapa[nuevoX][nuevoY] == '#' || visitado[nuevoX][nuevoY])
                continue;

            //Calcular los costos
            int nuevoG = actual.g + terreno(mapa[nuevoX][nuevoY]);
            int h = heuristica(nuevoX, nuevoY, gx, gy);
            Nodo vecino(nuevoX, nuevoY, nuevoG, h);

            //Explora todos los nodos de la lista abierta  
            bool camino_mejor_existe = false;
            for (const auto& n : abierta) {
                if (n.x == nuevoX && n.y == nuevoY && n.g <= nuevoG) {
                    camino_mejor_existe = true;
                    break;
                }
            }

            
            if (!camino_mejor_existe) {
                abierta.push_back(vecino);
                padre[nuevoX][nuevoY] = actual;
            }
        }
    }

    cout << "\nNo se encontró el camino\n";
}

//Marcar el camino correcto
void marcarCamino(int gx, int gy) {
    Nodo actual = padre[gx][gy];
    while (actual.x != -1 && actual.y != -1) {
        if (mapa[actual.x][actual.y] == '.')
            mapa[actual.x][actual.y] = '+';
        actual = padre[actual.x][actual.y];
    }
}

//Mostrar el mapa
void mostrarMapa() {
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j)
            cout << mapa[i][j];
        cout << '\n';
    }
}

int main() {
    int sx = 0, sy = 0; //inicio
    int ex, ey; //Destino

    srand(time(nullptr));

    cout << "Ingresar la cantidad de filas: ";
    cin >> filas;
    cout << "Ingresar la cantidad de columnas: ";
    cin >> columnas;

    mapa.resize(filas, vector<char>(columnas));
    visitado.resize(filas, vector<int>(columnas, 0));
    padre.resize(filas, vector<Nodo>(columnas));

    // Mapa aleatorio
    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            int r = rand() % 10; //numero aleatorio de 0-9
            mapa[i][j] = (r < 6) ? '.' : (r < 8) ? 'A' : '#'; 
        }
    }

    cout << "\nMapa generado\n";
    mostrarMapa();

    do {
        cout << "Ingresar coordenadas de E: ";
        cin >> ex >> ey;
    } while (!valido(ex, ey) || mapa[ex][ey] == '#');

    do {
        cout << "Ingresar coordenadas de S: ";
        cin >> sx >> sy;
    } while (!valido(sx, sy) || mapa[sx][sy] == '#' || (ex == sx && ey == sy));

    mapa[ex][ey] = 'E';
    mapa[sx][sy] = 'S';

    char opcio;
    //Limpia toda la informacion anterior 
    do {
        for (int i = 0; i < filas; ++i) {
            for (int j = 0; j < columnas; ++j) {
                visitado[i][j] = 0;
                if (mapa[i][j] == '+') mapa[i][j] = '.';
            }
        }

        cout << "\nCalcular camino\n";
        caminocorto(ex, ey, sx, sy);
        marcarCamino(sx, sy);

        cout << "\nMapa actualizado:\n";
        mostrarMapa();

        cout << "\nDeseas agregar un nuevo obstaculo?: (s/n): ";
        cin >> opcio;

        if (opcio == 's' || opcio == 'S') {
            int ox, oy;
            do {
                cout << "Coordenadas del nuevo obstaculo (x y): ";
                cin >> ox >> oy;
            } while (!valido(ox, oy) || mapa[ox][oy] == 'E' || mapa[ox][oy] == 'S');

            mapa[ox][oy] = '#';
        }

    } while (opcio == 's' || opcio == 'S');

    return 0;
}
