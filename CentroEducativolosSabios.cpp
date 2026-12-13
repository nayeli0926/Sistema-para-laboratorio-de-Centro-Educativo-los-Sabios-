// CentroEducativolosSabios.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;


class Computadora {
private:
   
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
   
    Computadora(const string& cod, const string& mrc, int ram) {
        codigo = cod;
        marca = mrc;

        // Valido que la RAM inicial sea mayor que cero.
        if (ram > 0) {
            memoriaRAM = ram;
        }
        else {
            memoriaRAM = 4;
            cout << "Aviso: La RAM ingresada no era mayor que cero. Se asigno "
                << memoriaRAM << " GB por defecto al equipo " << codigo << ".\n";
        }

        disponible = true;
        danada = false;
    }

    // Metodos get para leer los atributos privados cuando lo necesito.
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    // Metodos set para actualizar datos controlados.
    void setCodigo(const string& cod) { codigo = cod; }
    void setMarca(const string& mrc) { marca = mrc; }

    // Valido en setMemoriaRAM que el valor nuevo sea mayor que cero.
    bool setMemoriaRAM(int ram) {
        if (ram > 0) {
            memoriaRAM = ram;
            return true;
        }
        return false;
    }

    // Solo asigno el equipo si no esta dañado y si se encuentra disponible.
    bool asignar() {
        if (danada) {
            cout << "No se puede asignar el equipo [" << codigo
                << "] porque se encuentra reportado como danado.\n";
            return false;
        }
        if (!disponible) {
            cout << "No se puede asignar el equipo [" << codigo
                << "] porque actualmente esta ocupado.\n";
            return false;
        }
        disponible = false;
        cout << "Equipo [" << codigo << "] asignado correctamente.\n";
        return true;
    }

    // Solo libero un equipo que este ocupado; si ya esta libre, aviso.
    bool liberar() {
        if (disponible) {
            cout << "No se puede liberar el equipo [" << codigo
                << "] porque ya se encuentra disponible (no esta ocupado).\n";
            return false;
        }
        disponible = true;
        cout << "Equipo [" << codigo << "] liberado y ahora esta disponible.\n";
        return true;
    }

    // Reporto el daño y dejo el equipo no disponible para que no se asigne.
    bool reportarDano() {
        if (danada) {
            cout << "El equipo [" << codigo << "] ya estaba reportado como danado.\n";
            return false;
        }
        danada = true;
        disponible = false;
        cout << "Dano reportado en el equipo [" << codigo
            << "]. Queda no disponible hasta ser reparado.\n";
        return true;
    }

    // Reparo el equipo solo si estaba dañado y lo vuelvo a dejar disponible.
    bool reparar() {
        if (!danada) {
            cout << "No es necesario reparar el equipo [" << codigo
                << "] porque no presenta danos.\n";
            return false;
        }
        danada = false;
        disponible = true;
        cout << "Equipo [" << codigo << "] reparado y habilitado como disponible.\n";
        return true;
    }

    // Muestro la información completa del equipo y su estado actual.
    void mostrarInformacion() const {
        string estadoUso = danada ? "No asignable (Danada)" : (disponible ? "Disponible" : "Ocupada");
        string estadoFisico = danada ? "Danada" : "Sin danos";

        cout << "----------------------------------------\n";
        cout << "Codigo       : " << codigo << "\n";
        cout << "Marca        : " << marca << "\n";
        cout << "Memoria RAM  : " << memoriaRAM << " GB\n";
        cout << "Estado de uso: " << estadoUso << "\n";
        cout << "Estado fisico: " << estadoFisico << "\n";
        cout << "----------------------------------------\n";
    }
};


namespace {
    int leerEnteroPositivo(const string& mensaje) {
        int valor = 0;
        while (true) {
            cout << mensaje;
            if (cin >> valor && valor > 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
            cout << "Entrada invalida. Ingrese un numero entero mayor que cero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    int leerEnteroRango(const string& mensaje, int minVal, int maxVal) {
        int valor = 0;
        while (true) {
            cout << mensaje;
            if (cin >> valor && valor >= minVal && valor <= maxVal) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
            cout << "Opcion invalida. Ingrese un numero entre " << minVal
                << " y " << maxVal << ".\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    string leerTextoNoVacio(const string& mensaje) {
        string texto;
        while (true) {
            cout << mensaje;
            getline(cin, texto);
            if (!texto.empty()) {
                return texto;
            }
            cout << "El campo no puede estar vacio. Intente nuevamente.\n";
        }
    }

    void listarEquiposResumen(const vector<Computadora>& equipos) {
        cout << "\nEquipos registrados:\n";
        for (size_t i = 0; i < equipos.size(); ++i) {
            cout << (i + 1) << ". [" << equipos[i].getCodigo() << "] - "
                << equipos[i].getMarca() << " (" << equipos[i].getMemoriaRAM() << " GB)\n";
        }
    }

    void mostrarTodos(const vector<Computadora>& equipos) {
        cout << "\n== INVENTARIO DEL LABORATORIO (CENTRO EDUCATIVO LOS SABIOS) ==\n";
        for (size_t i = 0; i < equipos.size(); ++i) {
            equipos[i].mostrarInformacion();
        }
    }

    void mostrarMenu() {
        cout << "\n== MENU - LABORATORIO DE INFORMATICA ==\n";
        cout << "1. Asignar un equipo\n";
        cout << "2. Liberar un equipo\n";
        cout << "3. Reportar dano de un equipo\n";
        cout << "4. Reparar un equipo\n";
        cout << "5. Actualizar memoria RAM de un equipo (setMemoriaRAM)\n";
        cout << "6. Mostrar informacion de un equipo\n";
        cout << "7. Mostrar todos los equipos\n";
        cout << "8. Salir\n";
    }
}

int main() {
    // Guardo los objetos en un vector<Computadora> y exijo al menos 3 equipos.
    vector<Computadora> laboratorio;
    const int cantidadMinima = 3;

    cout << "== REGISTRO INICIAL DE COMPUTADORAS CENTRO EDUCATIVO LOS SABIOS ==\n";
    int cantidadEquipos = leerEnteroRango(
        "Cuantas computadoras desea registrar? (minimo 3): ",
        cantidadMinima,
        100
    );

    // Registro cada computadora desde teclado y la agrego con push_back().
    for (int i = 0; i < cantidadEquipos; ++i) {
        cout << "\n--- Equipo #" << (i + 1) << " ---\n";
        string codigo = leerTextoNoVacio("Ingrese el codigo del equipo: ");
        string marca = leerTextoNoVacio("Ingrese la marca del equipo: ");
        int ram = leerEnteroPositivo("Ingrese la memoria RAM (GB, mayor que 0): ");

        Computadora nuevaComputadora(codigo, marca, ram);
        laboratorio.push_back(nuevaComputadora);
    }

    // Ciclo del menu para operar sobre los equipos hasta elegir salir.
    bool salir = false;
    while (!salir) {
        mostrarMenu();
        int opcion = leerEnteroRango("Seleccione una opcion (1-8): ", 1, 8);

        if (opcion == 7) {
            mostrarTodos(laboratorio);
            continue;
        }

        if (opcion == 8) {
            salir = true;
            cout << "Saliendo del sistema del laboratorio. Hasta pronto.\n";
            continue;
        }

        listarEquiposResumen(laboratorio);
        int indice = leerEnteroRango(
            "Seleccione el numero del equipo (1-" + to_string(laboratorio.size()) + "): ",
            1,
            static_cast<int>(laboratorio.size())
        ) - 1;

        Computadora& equipoSeleccionado = laboratorio[static_cast<size_t>(indice)];

        switch (opcion) {
        case 1:
            equipoSeleccionado.asignar();
            break;
        case 2:
            equipoSeleccionado.liberar();
            break;
        case 3:
            equipoSeleccionado.reportarDano();
            break;
        case 4:
            equipoSeleccionado.reparar();
            break;
        case 5: {
            int nuevaRAM = 0;
            cout << "Ingrese la nueva memoria RAM (GB): ";
            if (cin >> nuevaRAM) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                if (equipoSeleccionado.setMemoriaRAM(nuevaRAM)) {
                    cout << "Memoria RAM actualizada a "
                        << equipoSeleccionado.getMemoriaRAM() << " GB.\n";
                }
                else {
                    cout << "No se actualizo la RAM: el valor debe ser mayor que cero.\n";
                }
            }
            else {
                cout << "Entrada invalida para la memoria RAM.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            break;
        }
        case 6:
            equipoSeleccionado.mostrarInformacion();
            break;
        default:
            cout << "Opcion no valida.\n";
            break;
        }
    }

    return 0;
}
// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
