// Práctica Clases y objetos.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <string>
#include <vector>

using namespace std; 

class Computadora {
private:
    string codigo, marca;
    int memoriaRAM;
    bool disponible, danada;

public:
    // Constructor
    Computadora(string c, string m, int ram) {
        codigo = c;
        marca = m;
        memoriaRAM = ram > 0 ? ram : 1;
        disponible = true;
        danada = false;
    }

    // Metodos GET
    string getCodigo() { return codigo; }
    string getMarca() { return marca; }
    int getMemoriaRAM() { return memoriaRAM; }
    bool getDisponible() { return disponible; }
    bool getDanada() { return danada; }

    // Metodos SET
    void setCodigo(string c) { codigo = c; }
    void setMarca(string m) { marca = m; }

    void setMemoriaRAM(int ram) {
        if (ram > 0)
            memoriaRAM = ram;
        else
            cout << "Error: RAM debe ser mayor que cero.\n";
    }

    // Asignar computadora
    void asignar() {
        if (danada)
            cout << "No se puede asignar: equipo danado.\n";
        else if (!disponible)
            cout << "El equipo ya esta ocupado.\n";
        else {
            disponible = false;
            cout << "Equipo asignado correctamente.\n";
        }
    }

    // Liberar computadora
    void liberar() {
        if (danada)
            cout << "No se puede liberar un equipo danado.\n";
        else if (disponible)
            cout << "El equipo ya esta disponible.\n";
        else {
            disponible = true;
            cout << "Equipo liberado correctamente.\n";
        }
    }

    // Reportar dano
    void reportarDano() {
        if (danada)
            cout << "El equipo ya esta danado.\n";
        else {
            danada = true;
            disponible = false;
            cout << "Dano reportado correctamente.\n";
        }
    }

    // Reparar computadora
    void reparar() {
        if (!danada)
            cout << "El equipo no tiene danos.\n";
        else {
            danada = false;
            disponible = true;
            cout << "Equipo reparado correctamente.\n";
        }
    }

    // Mostrar informacion
    void mostrarInformacion() {
        cout << "\nCodigo: " << codigo;
        cout << "\nMarca: " << marca;
        cout << "\nRAM: " << memoriaRAM << " GB";

        if (danada)
            cout << "\nEstado: Danada\n";
        else if (disponible)
            cout << "\nEstado: Disponible\n";
        else
            cout << "\nEstado: Ocupada\n";
    }
};

int main() {
    vector<Computadora> equipos;
    string codigo, marca;
    int ram, opcion, numero;

    cout << "LABORATORIO DE INFORMATICA LOS SABIOS\n";

    // Registrar tres computadoras
    for (int i = 0; i < 3; i++) {
        cout << "\nComputadora " << i + 1 << endl;

        cout << "Codigo: ";
        cin >> codigo;

        cout << "Marca: ";
        cin >> marca;

        do {
            cout << "Memoria RAM (GB): ";
            cin >> ram;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                ram = 0;
            }

            if (ram <= 0)
                cout << "La RAM debe ser mayor que cero.\n";

        } while (ram <= 0);

        Computadora pc(codigo, marca, ram);
        equipos.push_back(pc);
    }

    // Menu principal
    do {
        cout << "\n===== MENU PRINCIPAL =====\n";
        cout << "1. Mostrar todos los equipos\n";
        cout << "2. Asignar equipo\n";
        cout << "3. Liberar equipo\n";
        cout << "4. Reportar dano\n";
        cout << "5. Reparar equipo\n";
        cout << "6. Mostrar informacion de un equipo\n";
        cout << "0. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = -1;
        }

        if (opcion == 1) {
            for (int i = 0; i < equipos.size(); i++) {
                cout << "\nEquipo " << i + 1 << endl;
                equipos[i].mostrarInformacion();
            }
        }
        else if (opcion >= 2 && opcion <= 6) {
            cout << "\nEquipos registrados:\n";

            for (int i = 0; i < equipos.size(); i++)
                cout << i + 1 << ". "
                << equipos[i].getCodigo() << endl;

            cout << "Seleccione el equipo: ";
            cin >> numero;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                numero = 0;
            }

            if (numero < 1 || numero > equipos.size()) {
                cout << "Equipo no valido.\n";
            }
            else {
                switch (opcion) {
                case 2:
                    equipos[numero - 1].asignar();
                    break;
                case 3:
                    equipos[numero - 1].liberar();
                    break;
                case 4:
                    equipos[numero - 1].reportarDano();
                    break;
                case 5:
                    equipos[numero - 1].reparar();
                    break;
                case 6:
                    equipos[numero - 1].mostrarInformacion();
                    break;
                }
            }
        }
        else if (opcion == 0) {
            cout << "Programa finalizado.\n";
        }
        else {
            cout << "Opcion no valida.\n";
        }

    } while (opcion != 0);

    return 0;

}

