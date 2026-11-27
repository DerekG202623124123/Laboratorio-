#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX = 20;                 // capacidad maxima de reservas
const string PREFIJO = "Sr-";

string leerTexto(string mensaje);
int leerEntero(string mensaje);
string leerTextoValido(string mensaje);

void registrarReserva(string &nombre, string &apellido, int &habitacion, int &cantNoches);
void mostrarReserva(string nombre, string apellido, int habitacion, int cantNoches, int indice);

int buscarHabitacion(int habitaciones[], int total, int habitacion);
void registrarReservas(string nombres[], string apellidos[], int habitaciones[], int noches[], int &total);
void mostrarReservas(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

void buscarHuespedes(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

int buscarReserva(string nombres[], string apellidos[], int habitaciones[], int total,
                  int habitacion, string nombre, string apellido);
void actualizarNoches(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

void reducirNoches(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

void ampliarReserva(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

string generarCodigo(string nombre, string apellido, int habitacion);
void mostrarCodigos(string nombres[], string apellidos[], int habitaciones[], int total);

void buscarPorApellido(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

bool corregirNombre(string &nombre, string fragmento, string nuevo);
bool agregarPrefijo(string &nombre);
bool quitarPrefijo(string &nombre);
void menuCorreccion(string nombres[], string apellidos[], int habitaciones[], int total);

void mostrarMenu();
void mostrarResumen(string nombres[], string apellidos[], int habitaciones[], int noches[], int total);

int main() {
    // Todas las variables se declaran aqui
    string nombres[MAX];
    string apellidos[MAX];
    int habitaciones[MAX];
    int noches[MAX];
    int total = 0;       // reservas activas registradas
    int opcion;

    do {
        mostrarMenu();
        opcion = leerEntero("Elija una opcion: ");
        cout << endl;

        switch (opcion) {
            case 1: registrarReservas(nombres, apellidos, habitaciones, noches, total); break;
            case 2: mostrarReservas(nombres, apellidos, habitaciones, noches, total); break;
            case 3: buscarHuespedes(nombres, apellidos, habitaciones, noches, total); break;
            case 4: actualizarNoches(nombres, apellidos, habitaciones, noches, total); break;
            case 5: reducirNoches(nombres, apellidos, habitaciones, noches, total); break;
            case 6: ampliarReserva(nombres, apellidos, habitaciones, noches, total); break;
            case 7: mostrarCodigos(nombres, apellidos, habitaciones, total); break;
            case 8: buscarPorApellido(nombres, apellidos, habitaciones, noches, total); break;
            case 9: menuCorreccion(nombres, apellidos, habitaciones, total); break;
            case 10: mostrarResumen(nombres, apellidos, habitaciones, noches, total); break;
            case 0: cout << "Saliendo del sistema. Hasta luego." << endl; break;
            default: cout << "Opcion invalida. Elija un numero del 0 al 10." << endl;
        }
    } while (opcion != 0);   // termina unicamente al elegir Salir

    return 0;
}

// Lee una linea completa (permite nombres compuestos, por eso getline)
string leerTexto(string mensaje) {
    string texto;
    cout << mensaje;
    getline(cin, texto);
    return texto;
}

// Lee un entero validando que se escriba un numero
int leerEntero(string mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(10000, '\n');
            return valor;
        }
        if (cin.eof()) exit(0);   // fin de la entrada: evita ciclo infinito
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Entrada invalida. Escriba un numero entero." << endl;
    }
}

// Lee un texto que no sea vacio y tenga al menos 3 caracteres
string leerTextoValido(string mensaje) {
    string texto;
    while (true) {
        texto = leerTexto(mensaje);
        if (cin.eof()) exit(0);
        if (texto.empty()) {
            cout << "Error: no puede estar vacio." << endl;
        } else if (texto.length() < 3) {
            cout << "Error: debe tener al menos 3 caracteres." << endl;
        } else {
            return texto;
        }
    }
}

// Parametros por referencia: la funcion llena las variables de quien la llama
void registrarReserva(string &nombre, string &apellido, int &habitacion, int &cantNoches) {
    nombre = leerTextoValido("Nombre: ");
    apellido = leerTextoValido("Apellido: ");
    do {
        habitacion = leerEntero("Numero de habitacion: ");
        if (habitacion <= 0) cout << "Error: la habitacion debe ser positiva." << endl;
    } while (habitacion <= 0);
    do {
        cantNoches = leerEntero("Noches reservadas: ");
        if (cantNoches <= 0) cout << "Error: las noches deben ser mayores que cero." << endl;
    } while (cantNoches <= 0);
}

void mostrarReserva(string nombre, string apellido, int habitacion, int cantNoches, int indice) {
    cout << "[" << indice << "] " << nombre << " " << apellido
         << " | Habitacion: " << habitacion
         << " | Noches: " << cantNoches << endl;
}

// Devuelve el indice de la reserva activa de esa habitacion o -1 si esta libre
int buscarHabitacion(int habitaciones[], int total, int habitacion) {
    for (int i = 0; i < total; i++) {
        if (habitaciones[i] == habitacion) return i;
    }
    return -1;
}

void registrarReservas(string nombres[], string apellidos[], int habitaciones[], int noches[], int &total) {
    if (total >= MAX) {
        cout << "Hotel lleno (" << MAX << " reservas). No se puede registrar mas." << endl;
        return;
    }
    int libres = MAX - total;
    int n;
    do {
        n = leerEntero("Cuantas reservas desea registrar (1 a " + to_string(libres) + ")? ");
        if (n < 1 || n > libres) cout << "Error: cantidad fuera de rango." << endl;
    } while (n < 1 || n > libres);

    int registradas = 0;
    while (registradas < n) {
        cout << "\n--- Reserva " << (registradas + 1) << " de " << n << " ---" << endl;
        string nombre, apellido;
        int habitacion, cantNoches;
        registrarReserva(nombre, apellido, habitacion, cantNoches);

        // Una habitacion solo puede tener una reserva activa
        if (buscarHabitacion(habitaciones, total, habitacion) != -1) {
            cout << "Error: la habitacion " << habitacion << " ya tiene una reserva activa." << endl;
        } else {
            nombres[total] = nombre;
            apellidos[total] = apellido;
            habitaciones[total] = habitacion;
            noches[total] = cantNoches;
            total++;
            registradas++;
            cout << "Reserva registrada correctamente." << endl;
        }
    }
}

void mostrarReservas(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    cout << "=== LISTADO DE RESERVAS ===" << endl;
    for (int i = 0; i < total; i++) {
        mostrarReserva(nombres[i], apellidos[i], habitaciones[i], noches[i], i);
    }
}

void buscarHuespedes(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    string parte = leerTexto("Parte del nombre a buscar: ");
    if (parte.empty()) {
        cout << "Error: el texto no puede estar vacio." << endl;
        return;
    }
    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        // find() devuelve la posicion dentro del texto o string::npos si no esta
        if (nombres[i].find(parte) != string::npos) {
            cout << "[" << i << "] " << nombres[i] << " | Apellido: " << apellidos[i]
                 << " | Habitacion: " << habitaciones[i]
                 << " | Noches: " << noches[i] << endl;
            encontrados++;
        }
    }
    if (encontrados == 0) cout << "No se encontraron huespedes con \"" << parte << "\"." << endl;
    else cout << "Coincidencias: " << encontrados << endl;
}

// Identifica la reserva por habitacion y verifica nombre y apellido con compare().
// Devuelve el indice o -1 si no existe o los datos no coinciden.
int buscarReserva(string nombres[], string apellidos[], int habitaciones[], int total,
                  int habitacion, string nombre, string apellido) {
    int pos = buscarHabitacion(habitaciones, total, habitacion);
    if (pos == -1) return -1;
    if (nombres[pos].compare(nombre) == 0 && apellidos[pos].compare(apellido) == 0) return pos;
    return -1;
}

void actualizarNoches(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    int hab = leerEntero("Numero de habitacion: ");
    string nombre = leerTexto("Nombre exacto: ");
    string apellido = leerTexto("Apellido exacto: ");
    int pos = buscarReserva(nombres, apellidos, habitaciones, total, hab, nombre, apellido);
    if (pos == -1) {
        cout << "Reserva no encontrada (revise habitacion, nombre y apellido)." << endl;
        return;
    }
    int nuevas = leerEntero("Nuevas noches: ");
    if (nuevas <= 0) {
        cout << "Error: las noches deben ser mayores que cero. No se modifico nada." << endl;
        return;
    }
    cout << "Noches anteriores: " << noches[pos] << " | Noches nuevas: " << nuevas << endl;
    noches[pos] = nuevas;
}

void reducirNoches(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    int hab = leerEntero("Numero de habitacion: ");
    string nombre = leerTexto("Nombre exacto: ");
    string apellido = leerTexto("Apellido exacto: ");
    int pos = buscarReserva(nombres, apellidos, habitaciones, total, hab, nombre, apellido);
    if (pos == -1) {
        cout << "Reserva no encontrada." << endl;
        return;
    }
    int reduccion = leerEntero("Noches a reducir: ");
    if (reduccion <= 0) {
        cout << "Error: la reduccion debe ser positiva. Sin cambios." << endl;
    } else if (reduccion >= noches[pos]) {
        // No se permite dejar la reserva en 0 noches: esta operacion no cancela la reserva
        cout << "Error: la reduccion debe ser menor que las noches actuales ("
             << noches[pos] << "). Sin cambios." << endl;
    } else {
        noches[pos] -= reduccion;
        cout << "Salida anticipada registrada. Noches restantes: " << noches[pos] << endl;
    }
}

void ampliarReserva(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    // Busqueda parcial con find() para ubicar al huesped
    string parte = leerTexto("Parte del nombre del huesped: ");
    bool hay = false;
    for (int i = 0; i < total; i++) {
        if (!parte.empty() && nombres[i].find(parte) != string::npos) {
            mostrarReserva(nombres[i], apellidos[i], habitaciones[i], noches[i], i);
            hay = true;
        }
    }
    if (!hay) {
        cout << "No hay coincidencias." << endl;
        return;
    }
    int hab = leerEntero("Numero de habitacion de la reserva: ");
    string nombre = leerTexto("Nombre exacto: ");
    string apellido = leerTexto("Apellido exacto: ");
    int pos = buscarReserva(nombres, apellidos, habitaciones, total, hab, nombre, apellido);
    if (pos == -1) {
        cout << "Reserva no encontrada." << endl;
        return;
    }
    int extra = leerEntero("Noches a ampliar: ");
    if (extra <= 0) {
        cout << "Error: la ampliacion debe ser mayor que cero. Sin cambios." << endl;
        return;
    }
    int anterior = noches[pos];
    noches[pos] += extra;
    cout << "Duracion anterior: " << anterior << " | Duracion nueva: " << noches[pos] << endl;
}

// Tres primeras letras del nombre + tres del apellido + numero de habitacion.
// substr(0,3) solo se usa si la longitud es de al menos 3 caracteres.
string generarCodigo(string nombre, string apellido, int habitacion) {
    string codigo = "";
    if (nombre.length() >= 3) codigo += nombre.substr(0, 3);
    else codigo += nombre;
    if (apellido.length() >= 3) codigo += apellido.substr(0, 3);
    else codigo += apellido;
    codigo += to_string(habitacion);
    return codigo;
}

void mostrarCodigos(string nombres[], string apellidos[], int habitaciones[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    cout << "=== CODIGOS DE RESERVA ===" << endl;
    for (int i = 0; i < total; i++) {
        cout << "[" << i << "] " << nombres[i] << " " << apellidos[i]
             << " -> " << generarCodigo(nombres[i], apellidos[i], habitaciones[i]) << endl;
    }
}

void buscarPorApellido(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    string apellido = leerTexto("Apellido a consultar: ");
    int contador = 0;
    for (int i = 0; i < total; i++) {
        if (apellidos[i].compare(apellido) == 0) {
            mostrarReserva(nombres[i], apellidos[i], habitaciones[i], noches[i], i);
            contador++;
        }
    }
    if (contador == 0) cout << "No hay reservas con el apellido \"" << apellido << "\"." << endl;
    else cout << "Reservas encontradas: " << contador << endl;
}

// Sustituye "fragmento" por "nuevo" solo si find() lo encuentra
bool corregirNombre(string &nombre, string fragmento, string nuevo) {
    if (fragmento.empty()) return false;
    size_t pos = nombre.find(fragmento);
    if (pos == string::npos) return false;
    nombre.replace(pos, fragmento.length(), nuevo);
    return true;
}

// Inserta el prefijo solo si el nombre aun no lo tiene
bool agregarPrefijo(string &nombre) {
    if (nombre.find(PREFIJO) == 0) return false;   // ya empieza con "Sr-"
    nombre.insert(0, PREFIJO);
    return true;
}

// Elimina el prefijo solo si el nombre empieza con el
bool quitarPrefijo(string &nombre) {
    if (nombre.find(PREFIJO) != 0) return false;
    nombre.erase(0, PREFIJO.length());
    return true;
}

void menuCorreccion(string nombres[], string apellidos[], int habitaciones[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    int hab = leerEntero("Numero de habitacion de la reserva: ");
    int pos = buscarHabitacion(habitaciones, total, hab);
    if (pos == -1) {
        cout << "No existe reserva activa en esa habitacion." << endl;
        return;
    }
    cout << "Huesped: " << nombres[pos] << " " << apellidos[pos] << endl;
    cout << "1. Reemplazar una parte del nombre" << endl;
    cout << "2. Agregar prefijo " << PREFIJO << endl;
    cout << "3. Quitar prefijo " << PREFIJO << endl;
    int op = leerEntero("Operacion: ");

    string antes = nombres[pos];
    string copia = nombres[pos];     // se edita una copia y luego se confirma
    bool ok = false;

    if (op == 1) {
        string frag = leerTexto("Fragmento a reemplazar: ");
        string nuevo = leerTexto("Texto nuevo: ");
        ok = corregirNombre(copia, frag, nuevo);
        if (!ok) cout << "El fragmento no existe en el nombre. Sin cambios." << endl;
    } else if (op == 2) {
        ok = agregarPrefijo(copia);
        if (!ok) cout << "El nombre ya tiene el prefijo. Sin cambios." << endl;
    } else if (op == 3) {
        ok = quitarPrefijo(copia);
        if (!ok) cout << "El nombre no tiene el prefijo. Sin cambios." << endl;
    } else {
        cout << "Operacion invalida." << endl;
    }

    if (ok) {
        if (copia.empty()) {
            cout << "Error: el nombre no puede quedar vacio. Sin cambios." << endl;
        } else {
            nombres[pos] = copia;
            cout << "Antes: " << antes << " | Despues: " << nombres[pos] << endl;
        }
    }
}

void mostrarMenu() {
    cout << "\n===== SISTEMA DE RESERVAS DE HOTEL =====" << endl;
    cout << " 1. Registrar reservas" << endl;
    cout << " 2. Listar reservas" << endl;
    cout << " 3. Buscar huespedes (nombre parcial)" << endl;
    cout << " 4. Actualizar noches" << endl;
    cout << " 5. Salida anticipada (reducir noches)" << endl;
    cout << " 6. Ampliar reserva" << endl;
    cout << " 7. Codigos de reserva" << endl;
    cout << " 8. Consultar por apellido" << endl;
    cout << " 9. Corregir nombre de huesped" << endl;
    cout << "10. Resumen" << endl;
    cout << " 0. Salir" << endl;
}

void mostrarResumen(string nombres[], string apellidos[], int habitaciones[], int noches[], int total) {
    if (total == 0) {
        cout << "No hay reservas registradas." << endl;
        return;
    }
    int suma = 0;
    int mayor = 0;   // indice de la reserva de mayor duracion
    for (int i = 0; i < total; i++) {
        suma += noches[i];
        if (noches[i] > noches[mayor]) mayor = i;
    }
    cout << "=== RESUMEN ===" << endl;
    cout << "Total de reservas: " << total << endl;
    cout << "Total de noches: " << suma << endl;
    cout << "Mayor duracion: " << nombres[mayor] << " " << apellidos[mayor]
         << " (habitacion " << habitaciones[mayor] << ") con " << noches[mayor] << " noches" << endl;
}
