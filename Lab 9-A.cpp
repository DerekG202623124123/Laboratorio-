#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int MAX = 20;           // capacidad maxima de productos
const int STOCK_BAJO = 5;     // menos de 5 unidades = alerta
const string PREFIJO = "PRO-";

string leerTexto(string mensaje);
int leerEntero(string mensaje);
string leerTextoValido(string mensaje);

void registrarProducto(string &nombre, string &marca, int &cantidad);
void mostrarProducto(string nombre, string marca, int cantidad, int indice);

void registrarProductos(string productos[], string marcas[], int cantidades[], int &total);
void mostrarProductos(string productos[], string marcas[], int cantidades[], int total);

void buscarProductos(string productos[], string marcas[], int cantidades[], int total);

int buscarExacto(string productos[], string marcas[], int total, string nombre, string marca);
void actualizarStock(string productos[], string marcas[], int cantidades[], int total);

void registrarVenta(string productos[], string marcas[], int cantidades[], int total);

void reponerStock(string productos[], string marcas[], int cantidades[], int total);

string generarCodigo(string nombre);
void mostrarStockBajo(string productos[], string marcas[], int cantidades[], int total);

void buscarPorMarca(string productos[], string marcas[], int cantidades[], int total);

bool corregirNombre(string &nombre, string fragmento, string nuevo);
bool agregarPrefijo(string &nombre);
bool quitarPrefijo(string &nombre);
void menuCorreccion(string productos[], string marcas[], int total);

void mostrarMenu();
void mostrarResumen(string productos[], string marcas[], int cantidades[], int total);

int main() {
    // Todas las variables se declaran aqui
    string productos[MAX];
    string marcas[MAX];
    int cantidades[MAX];
    int total = 0;       // productos registrados actualmente
    int opcion;

    do {
        mostrarMenu();
        opcion = leerEntero("Elija una opcion: ");
        cout << endl;

        switch (opcion) {
            case 1: registrarProductos(productos, marcas, cantidades, total); break;
            case 2: mostrarProductos(productos, marcas, cantidades, total); break;
            case 3: buscarProductos(productos, marcas, cantidades, total); break;
            case 4: actualizarStock(productos, marcas, cantidades, total); break;
            case 5: registrarVenta(productos, marcas, cantidades, total); break;
            case 6: reponerStock(productos, marcas, cantidades, total); break;
            case 7: mostrarStockBajo(productos, marcas, cantidades, total); break;
            case 8: buscarPorMarca(productos, marcas, cantidades, total); break;
            case 9: menuCorreccion(productos, marcas, total); break;
            case 10: mostrarResumen(productos, marcas, cantidades, total); break;
            case 0: cout << "Saliendo del sistema. Hasta luego." << endl; break;
            default: cout << "Opcion invalida. Elija un numero del 0 al 10." << endl;
        }
    } while (opcion != 0);   // termina unicamente al elegir Salir

    return 0;
}

// Lee una linea completa (permite espacios, por eso getline)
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
        if (cin.eof()) exit(0);   // fin de la entrada: evita ciclo infinito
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
void registrarProducto(string &nombre, string &marca, int &cantidad) {
    nombre = leerTextoValido("Nombre del producto: ");
    marca = leerTextoValido("Marca: ");
    do {
        cantidad = leerEntero("Cantidad disponible: ");
        if (cantidad < 0) cout << "Error: la cantidad debe ser mayor o igual a 0." << endl;
    } while (cantidad < 0);
}

void mostrarProducto(string nombre, string marca, int cantidad, int indice) {
    cout << "[" << indice << "] Producto: " << nombre
         << " | Marca: " << marca
         << " | Stock: " << cantidad << endl;
}

void registrarProductos(string productos[], string marcas[], int cantidades[], int &total) {
    if (total >= MAX) {
        cout << "Inventario lleno (" << MAX << " productos). No se puede registrar mas." << endl;
        return;
    }
    int libres = MAX - total;
    int n;
    do {
        n = leerEntero("Cuantos productos desea registrar (1 a " + to_string(libres) + ")? ");
        if (n < 1 || n > libres) cout << "Error: cantidad fuera de rango." << endl;
    } while (n < 1 || n > libres);

    int registrados = 0;
    while (registrados < n) {
        cout << "\n--- Producto " << (registrados + 1) << " de " << n << " ---" << endl;
        string nombre, marca;
        int cantidad;
        registrarProducto(nombre, marca, cantidad);

        // No repetir el mismo nombre y marca (compare dentro de buscarExacto)
        if (buscarExacto(productos, marcas, total, nombre, marca) != -1) {
            cout << "Error: ese producto con esa marca ya esta registrado." << endl;
        } else {
            productos[total] = nombre;
            marcas[total] = marca;
            cantidades[total] = cantidad;
            total++;
            registrados++;
            cout << "Producto registrado correctamente." << endl;
        }
    }
}

void mostrarProductos(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    cout << "=== LISTADO DE PRODUCTOS ===" << endl;
    for (int i = 0; i < total; i++) {
        mostrarProducto(productos[i], marcas[i], cantidades[i], i);
    }
}

void buscarProductos(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    string palabra = leerTexto("Palabra a buscar en el nombre: ");
    if (palabra.empty()) {
        cout << "Error: la palabra no puede estar vacia." << endl;
        return;
    }
    int encontrados = 0;
    for (int i = 0; i < total; i++) {
        // find() devuelve la posicion dentro del texto o string::npos si no esta
        if (productos[i].find(palabra) != string::npos) {
            mostrarProducto(productos[i], marcas[i], cantidades[i], i);
            encontrados++;
        }
    }
    if (encontrados == 0) cout << "No se encontraron productos que contengan \"" << palabra << "\"." << endl;
    else cout << "Coincidencias: " << encontrados << endl;
}

// Devuelve el indice del producto (nombre + marca exactos) o -1 si no existe
int buscarExacto(string productos[], string marcas[], int total, string nombre, string marca) {
    for (int i = 0; i < total; i++) {
        if (productos[i].compare(nombre) == 0 && marcas[i].compare(marca) == 0) {
            return i;
        }
    }
    return -1;
}

void actualizarStock(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    string nombre = leerTexto("Nombre exacto del producto: ");
    string marca = leerTexto("Marca exacta: ");
    int pos = buscarExacto(productos, marcas, total, nombre, marca);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    int nuevo = leerEntero("Nuevo stock: ");
    if (nuevo < 0) {
        cout << "Error: el stock no puede ser negativo. No se modifico nada." << endl;
        return;
    }
    cout << "Stock anterior: " << cantidades[pos] << " | Stock nuevo: " << nuevo << endl;
    cantidades[pos] = nuevo;
}

void registrarVenta(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    string nombre = leerTexto("Nombre exacto del producto: ");
    string marca = leerTexto("Marca exacta: ");
    int pos = buscarExacto(productos, marcas, total, nombre, marca);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    int venta = leerEntero("Unidades a vender: ");
    if (venta <= 0) {
        cout << "Error: la venta debe ser mayor que cero. Stock sin cambios." << endl;
    } else if (venta > cantidades[pos]) {
        cout << "Error: stock insuficiente (disponible: " << cantidades[pos]
             << "). Stock sin cambios." << endl;
    } else {
        cantidades[pos] -= venta;
        cout << "Venta registrada. Stock restante: " << cantidades[pos] << endl;
    }
}

void reponerStock(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    // Ayuda de busqueda parcial con find() para ubicar el producto
    string parte = leerTexto("Escriba parte del nombre para ver coincidencias: ");
    bool hay = false;
    for (int i = 0; i < total; i++) {
        if (!parte.empty() && productos[i].find(parte) != string::npos) {
            mostrarProducto(productos[i], marcas[i], cantidades[i], i);
            hay = true;
        }
    }
    if (!hay) {
        cout << "No hay coincidencias." << endl;
        return;
    }
    string nombre = leerTexto("Nombre exacto del producto: ");
    string marca = leerTexto("Marca exacta: ");
    int pos = buscarExacto(productos, marcas, total, nombre, marca);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    int recibidas = leerEntero("Unidades recibidas: ");
    if (recibidas <= 0) {
        cout << "Error: la reposicion debe ser positiva. Stock sin cambios." << endl;
        return;
    }
    int anterior = cantidades[pos];
    cantidades[pos] += recibidas;
    cout << "Anterior: " << anterior << " | Recibida: " << recibidas
         << " | Total: " << cantidades[pos] << endl;
}

// substr(0,3) solo si el nombre tiene al menos 3 caracteres
string generarCodigo(string nombre) {
    if (nombre.length() >= 3) return nombre.substr(0, 3);
    return nombre;
}

void mostrarStockBajo(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    int bajos = 0;
    cout << "=== ALERTA: STOCK MENOR A " << STOCK_BAJO << " ===" << endl;
    for (int i = 0; i < total; i++) {
        if (cantidades[i] < STOCK_BAJO) {
            cout << "[ALERTA] " << productos[i] << " (" << marcas[i] << ") - Stock: "
                 << cantidades[i] << " - Codigo: " << generarCodigo(productos[i]) << endl;
            bajos++;
        }
    }
    if (bajos == 0) cout << "Ningun producto tiene stock bajo." << endl;
    else cout << "Productos con stock bajo: " << bajos << endl;
}

void buscarPorMarca(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    string marca = leerTexto("Marca a consultar: ");
    int contador = 0;
    for (int i = 0; i < total; i++) {
        if (marcas[i].compare(marca) == 0) {
            cout << "[" << i << "] " << productos[i] << " - Cantidad: " << cantidades[i] << endl;
            contador++;
        }
    }
    if (contador == 0) cout << "La marca \"" << marca << "\" no existe en el inventario." << endl;
    else cout << "Productos de la marca " << marca << ": " << contador << endl;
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
    if (nombre.find(PREFIJO) == 0) return false;   // ya empieza con "PRO-"
    nombre.insert(0, PREFIJO);
    return true;
}

// Elimina el prefijo solo si el nombre empieza con el
bool quitarPrefijo(string &nombre) {
    if (nombre.find(PREFIJO) != 0) return false;
    nombre.erase(0, PREFIJO.length());
    return true;
}

void menuCorreccion(string productos[], string marcas[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    string nombre = leerTexto("Nombre exacto del producto a corregir: ");
    string marca = leerTexto("Marca exacta: ");
    int pos = buscarExacto(productos, marcas, total, nombre, marca);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    cout << "1. Sustituir un fragmento del nombre" << endl;
    cout << "2. Agregar prefijo " << PREFIJO << endl;
    cout << "3. Quitar prefijo " << PREFIJO << endl;
    int op = leerEntero("Operacion: ");

    string antes = productos[pos];
    string copia = productos[pos];     // se edita una copia y se confirma si no hay duplicado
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
        } else if (buscarExacto(productos, marcas, total, copia, marca) != -1) {
            cout << "Error: ya existe un producto con ese nombre y marca. Sin cambios." << endl;
        } else {
            productos[pos] = copia;
            cout << "Antes: " << antes << " | Despues: " << productos[pos] << endl;
        }
    }
}

void mostrarMenu() {
    cout << "\n===== SISTEMA DE INVENTARIO =====" << endl;
    cout << " 1. Registrar productos" << endl;
    cout << " 2. Listar productos" << endl;
    cout << " 3. Buscar por nombre (parcial)" << endl;
    cout << " 4. Actualizar stock" << endl;
    cout << " 5. Registrar venta" << endl;
    cout << " 6. Reponer existencias" << endl;
    cout << " 7. Alertas de stock bajo" << endl;
    cout << " 8. Consultar por marca" << endl;
    cout << " 9. Corregir nombre de producto" << endl;
    cout << "10. Resumen" << endl;
    cout << " 0. Salir" << endl;
}

void mostrarResumen(string productos[], string marcas[], int cantidades[], int total) {
    if (total == 0) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    int suma = 0;
    int mayor = 0;   // indice del producto con mas stock
    for (int i = 0; i < total; i++) {
        suma += cantidades[i];
        if (cantidades[i] > cantidades[mayor]) mayor = i;
    }
    cout << "=== RESUMEN ===" << endl;
    cout << "Productos distintos: " << total << endl;
    cout << "Total de unidades: " << suma << endl;
    cout << "Mayor stock: " << productos[mayor] << " (" << marcas[mayor] << ") con "
         << cantidades[mayor] << " unidades" << endl;
}
