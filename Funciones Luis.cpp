#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <cstdlib>

using namespace std;

const int MAX_PRODUCTOS = 100;
const int MAX_VENTAS = 500;
const int DIAS_MES[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

struct Producto {
    int codigo;
    char nombre[30];
    float precio;
    int stock;
};

struct Venta {
    int codigoVenta;
    int codigoProducto;
    int cantidad;
    float total;
    int dia;
    int mes;
    int anio;
};

vector<Producto> productos;
vector<Venta> ventas;

int leerEntero(string mensaje, int minimo) {
    int valor;
    for (;;) {
        cout << mensaje;
        cin >> valor;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[ERROR] Debe ingresar un numero entero valido.\n";
        } else if (valor < minimo) {
            cout << "[AVISO] El valor debe ser mayor o igual a " << minimo << ".\n";
        } else {
            return valor;
        }
    }
}

float leerReal(string mensaje) {
    float valor;
    for (;;) {
        cout << mensaje;
        cin >> valor;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[ERROR] Debe ingresar un numero valido.\n";
        } else if (valor <= 0) {
            cout << "[AVISO] El valor debe ser mayor a 0.\n";
        } else {
            return valor;
        }
    }
}

void leerTexto(string mensaje, char destino[], int tam) {
    for (;;) {
        cout << mensaje;
        cin >> ws;
        cin.getline(destino, tam);
        if (destino[0] != '\0') {
            break;
        }
        cout << "[AVISO] El texto no puede estar vacio.\n";
    }
}

bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int diasDelMes(int mes, int anio) {
    if (mes == 2 && esBisiesto(anio)) {
        return 29;
    }
    return DIAS_MES[mes - 1];
}

bool fechaValida(int dia, int mes, int anio) {
    if (anio < 2000 || mes < 1 || mes > 12) return false;
    int maxDias = diasDelMes(mes, anio);
    return dia >= 1 && dia <= maxDias;
}

void leerFecha(int &dia, int &mes, int &anio) {
    for (;;) {
        dia = leerEntero("  Dia: ", 1);
        mes = leerEntero("  Mes: ", 1);
        anio = leerEntero("  Anio: ", 2000);
        if (fechaValida(dia, mes, anio)) {
            break;
        }
        cout << "[AVISO] Fecha inexistente en el calendario. Intente nuevamente.\n";
    }
}

int buscarProducto(int codigo) {
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

bool existeCodigo(int codigo) {
    return buscarProducto(codigo) != -1;
}

void mostrarProducto(const Producto &p) {
    cout << p.codigo << "\t| " << p.nombre << "\t\t| Bs. " << p.precio << "\t| " << p.stock << " uds.\n";
}

void mostrarProductos() {
    cout << "\n--- LISTADO DE PRODUCTOS (" << productos.size() << ") ---\n";
    if (productos.empty()) {
        cout << "No hay productos registrados.\n";
        return;
    }
    cout << "CODIGO\t| NOMBRE\t\t| PRECIO\t| STOCK\n";
    cout << "--------------------------------------------------------\n";
    for (int i = 0; i < (int)productos.size(); i++) {
        mostrarProducto(productos[i]);
    }
}

void ingresarModificacion(int &codigo, char nombre[], float &precio) {
    cout << "\n--- MODIFICAR PRODUCTO ---\n";
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(codigo)) {
        return;
    }
    leerTexto("Nuevo nombre: ", nombre, 30);
    precio = leerReal("Nuevo precio (Bs.): ");
}

void modificarProducto(int codigo, const char nombre[], float precio) {
    int pos = buscarProducto(codigo);
    if (pos == -1) {
        cout << "[AVISO] Producto no encontrado.\n";
        return;
    }
    strcpy(productos[pos].nombre, nombre);
    productos[pos].precio = precio;
    cout << "[OK] Producto modificado correctamente.\n";
}

void actualizarStock(Producto &p, int variacion) {
    p.stock += variacion;
}

void ingresarReposicion(int &codigo, int &unidades) {
    cout << "\n--- REPONER STOCK ---\n";
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(codigo)) {
        unidades = 0;
        return;
    }
    unidades = leerEntero("Unidades recibidas: ", 1);
}

void reponerStock(int codigo, int unidades) {
    int pos = buscarProducto(codigo);
    if (pos == -1) {
        cout << "[AVISO] Producto no encontrado.\n";
        return;
    }
    actualizarStock(productos[pos], unidades);
    cout << "[OK] Stock actualizado. Nuevo stock: " << productos[pos].stock << " uds.\n";
}

int generarCodigoVenta() {
    if (ventas.empty()) return 1;
    return ventas.back().codigoVenta + 1;
}

bool hayStock(int codigo, int cantidad) {
    int pos = buscarProducto(codigo);
    if (pos == -1) return false;
    return productos[pos].stock >= cantidad;
}

float calcularTotalVenta(int codigo, int cantidad) {
    int pos = buscarProducto(codigo);
    if (pos == -1) return 0;
    return productos[pos].precio * cantidad;
}

void ingresarVenta(int &codigo, int &cantidad, int &dia, int &mes, int &anio) {
    cout << "\n--- REGISTRAR VENTA ---\n";
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(codigo)) {
        cantidad = 0;
        return;
    }
    cantidad = leerEntero("Cantidad: ", 1);
    cout << "Fecha de la venta:\n";
    leerFecha(dia, mes, anio);
}

void registrarVenta(int codigo, int cantidad, int dia, int mes, int anio) {
    int pos = buscarProducto(codigo);
    if (pos == -1) {
        cout << "[AVISO] Producto no encontrado.\n";
        return;
    }
    if ((int)ventas.size() >= MAX_VENTAS) {
        cout << "[ERROR] Se alcanzo el maximo de " << MAX_VENTAS << " ventas.\n";
        return;
    }
    if (!hayStock(codigo, cantidad)) {
        cout << "[ERROR] Stock insuficiente. Disponible: " << productos[pos].stock << " uds.\n";
        return;
    }

    Venta v;
    v.codigoVenta = generarCodigoVenta();
    v.codigoProducto = codigo;
    v.cantidad = cantidad;
    v.total = calcularTotalVenta(codigo, cantidad);
    v.dia = dia;
    v.mes = mes;
    v.anio = anio;

    actualizarStock(productos[pos], -cantidad);
    ventas.push_back(v);

    cout << "[OK] Venta #" << v.codigoVenta << " registrada. Total: Bs. " << v.total << "\n";
}

float calcularValorInventario() {
    float total = 0;
    for (int i = 0; i < (int)productos.size(); i++) {
        total += productos[i].precio * productos[i].stock;
    }
    return total;
}

void mostrarValorInventario() {
    cout << "\n--- VALOR TOTAL DEL INVENTARIO ---\n";
    cout << "Valor total: Bs. " << calcularValorInventario() << "\n";
}

float calcularIngresosTotales() {
    float total = 0;
    for (int i = 0; i < (int)ventas.size(); i++) {
        total += ventas[i].total;
    }
    return total;
}

void mostrarIngresosTotales() {
    cout << "\n--- INGRESOS TOTALES POR VENTAS ---\n";
    cout << "Monto total: Bs. " << calcularIngresosTotales() << "\n";
}

void calcularIngresosPorMes(int anio, float ingresos[12]) {
    for (int m = 0; m < 12; m++) {
        ingresos[m] = 0;
    }
    for (int i = 0; i < (int)ventas.size(); i++) {
        if (ventas[i].anio == anio) {
            int m = ventas[i].mes - 1;
            ingresos[m] += ventas[i].total;
        }
    }
}

void mostrarIngresosPorMes(int anio) {
    const char NOMBRES_MES[12][12] = {
        "Enero", "Febrero", "Marzo", "Abril", "Mayo", "Junio",
        "Julio", "Agosto", "Septiembre", "Octubre", "Noviembre", "Diciembre"
    };
    float ingresos[12];
    calcularIngresosPorMes(anio, ingresos);

    cout << "\n--- INGRESOS POR MES (" << anio << ") ---\n";
    cout << "MES\t\t| INGRESOS (Bs.)\n";
    cout << "--------------------------------\n";
    for (int m = 0; m < 12; m++) {
        cout << NOMBRES_MES[m] << "\t\t| Bs. " << ingresos[m] << "\n";
    }
}
