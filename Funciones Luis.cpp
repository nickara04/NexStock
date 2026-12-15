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

void cargarProductos() {
    productos.clear();
    ifstream arch("productos.dat", ios::binary);
    if (!arch) {
        cout << "[INFO] No existe productos.dat. Lista vacia.\n";
        return;
    }
    Producto temp;
    while (arch.read((char*)&temp, sizeof(Producto))) {
        if ((int)productos.size() < MAX_PRODUCTOS) {
            productos.push_back(temp);
        }
    }
    arch.close();
    cout << "[INFO] " << productos.size() << " productos cargados desde disco.\n";
}

void guardarProductos() {
    ofstream arch("productos.dat", ios::binary | ios::trunc);
    if (!arch) {
        cout << "[ERROR] No se pudo abrir productos.dat para guardar.\n";
        return;
    }
    for (int i = 0; i < (int)productos.size(); i++) {
        arch.write((char*)&productos[i], sizeof(Producto));
    }
    arch.close();
    cout << "[OK] " << productos.size() << " productos guardados en disco.\n";
}

void cargarVentas() {
    ventas.clear();
    ifstream arch("ventas.dat", ios::binary);
    if (!arch) {
        cout << "[INFO] No existe ventas.dat. Historial vacio.\n";
        return;
    }
    Venta temp;
    while (arch.read((char*)&temp, sizeof(Venta))) {
        if ((int)ventas.size() < MAX_VENTAS) {
            ventas.push_back(temp);
        }
    }
    arch.close();
    cout << "[INFO] " << ventas.size() << " ventas cargadas desde disco.\n";
}

void guardarVentas() {
    ofstream arch("ventas.dat", ios::binary | ios::trunc);
    if (!arch) {
        cout << "[ERROR] No se pudo abrir ventas.dat para guardar.\n";
        return;
    }
    for (int i = 0; i < (int)ventas.size(); i++) {
        arch.write((char*)&ventas[i], sizeof(Venta));
    }
    arch.close();
    cout << "[OK] " << ventas.size() << " ventas guardadas en disco.\n";
}

void pausa() {
    system("pause");
}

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

bool confirmarAccion(string pregunta) {
    char respuesta;
    for (;;) {
        cout << pregunta << " (s/n): ";
        cin >> respuesta;
        if (respuesta == 's' || respuesta == 'S') return true;
        if (respuesta == 'n' || respuesta == 'N') return false;
        cout << "[AVISO] Respuesta no valida. Responda 's' o 'n'.\n";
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

int fechaComoNumero(int dia, int mes, int anio) {
    return anio * 10000 + mes * 100 + dia;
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

Producto ingresarProducto() {
    Producto p;
    cout << "\n--- REGISTRAR PRODUCTO ---\n";
    for (;;) {
        p.codigo = leerEntero("Codigo: ", 1);
        if (!existeCodigo(p.codigo)) {
            break;
        }
        cout << "[AVISO] Ese codigo ya esta registrado.\n";
    }
    leerTexto("Nombre: ", p.nombre, 30);
    p.precio = leerReal("Precio (Bs.): ");
    p.stock = leerEntero("Stock inicial: ", 0);
    return p;
}

void agregarProducto(const Producto &p) {
    if ((int)productos.size() >= MAX_PRODUCTOS) {
        cout << "[ERROR] Se alcanzo el maximo de " << MAX_PRODUCTOS << " productos.\n";
        return;
    }
    productos.push_back(p);
    cout << "[OK] Producto registrado correctamente.\n";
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

void consultarProducto(int codigo) {
    int pos = buscarProducto(codigo);
    if (pos == -1) {
        cout << "[AVISO] Producto no encontrado.\n";
        return;
    }
    cout << "\nCODIGO\t| NOMBRE\t\t| PRECIO\t| STOCK\n";
    cout << "--------------------------------------------------------\n";
    mostrarProducto(productos[pos]);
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

bool tieneVentas(int codigo) {
    for (int i = 0; i < (int)ventas.size(); i++) {
        if (ventas[i].codigoProducto == codigo) {
            return true;
        }
    }
    return false;
}

void ingresarEliminacion(int &codigo, bool &confirmado) {
    cout << "\n--- ELIMINAR PRODUCTO ---\n";
    codigo = leerEntero("Codigo del producto: ", 1);
    if (!existeCodigo(codigo)) {
        confirmado = false;
        return;
    }
    confirmado = confirmarAccion("Esta seguro de eliminar el producto?");
}

void eliminarProducto(int codigo, bool confirmado) {
    int pos = buscarProducto(codigo);
    if (pos == -1) {
        cout << "[AVISO] Producto no encontrado.\n";
        return;
    }
    if (!confirmado) {
        cout << "[INFO] Eliminacion cancelada.\n";
        return;
    }
    if (tieneVentas(codigo)) {
        cout << "[ERROR] No se puede eliminar: el producto tiene ventas registradas.\n";
        return;
    }
    productos.erase(productos.begin() + pos);
    cout << "[OK] Producto eliminado correctamente.\n";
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

void mostrarVentas() {
    cout << "\n--- HISTORIAL DE VENTAS (" << ventas.size() << ") ---\n";
    if (ventas.empty()) {
        cout << "No hay ventas registradas.\n";
        return;
    }
    cout << "COD. VENTA\t| COD. PROD.\t| CANTIDAD\t| TOTAL\t\t| FECHA\n";
    cout << "------------------------------------------------------------------------\n";
    for (int i = 0; i < (int)ventas.size(); i++) {
        cout << ventas[i].codigoVenta << "\t\t| "
             << ventas[i].codigoProducto << "\t\t| "
             << ventas[i].cantidad << "\t\t| Bs. "
             << ventas[i].total << "\t| "
             << ventas[i].dia << "/" << ventas[i].mes << "/" << ventas[i].anio << "\n";
    }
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

void mostrarStockBajo(int limite) {
    cout << "\n--- PRODUCTOS CON BAJO STOCK (<= " << limite << ") ---\n";
    int cont = 0;
    for (int i = 0; i < (int)productos.size(); i++) {
        if (productos[i].stock <= limite) {
            if (cont == 0) {
                cout << "CODIGO\t| NOMBRE\t\t| PRECIO\t| STOCK\n";
                cout << "--------------------------------------------------------\n";
            }
            mostrarProducto(productos[i]);
            cont++;
        }
    }
    if (cont == 0) {
        cout << "No hay productos con stock igual o menor al limite.\n";
    }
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

int calcularUnidadesVendidas(int codigo) {
    int total = 0;
    for (int i = 0; i < (int)ventas.size(); i++) {
        if (ventas[i].codigoProducto == codigo) {
            total += ventas[i].cantidad;
        }
    }
    return total;
}

int buscarMasVendido() {
    int mejor = -1;
    int maximo = 0;
    for (int i = 0; i < (int)productos.size(); i++) {
        int unidades = calcularUnidadesVendidas(productos[i].codigo);
        if (unidades > maximo) {
            maximo = unidades;
            mejor = productos[i].codigo;
        }
    }
    return mejor;
}

void mostrarMasVendido() {
    cout << "\n--- PRODUCTO MAS VENDIDO ---\n";
    int codigo = buscarMasVendido();
    if (codigo == -1) {
        cout << "Todavia no hay productos vendidos.\n";
        return;
    }
    int pos = buscarProducto(codigo);
    cout << "Codigo: " << productos[pos].codigo << "\n";
    cout << "Nombre: " << productos[pos].nombre << "\n";
    cout << "Unidades vendidas: " << calcularUnidadesVendidas(codigo) << "\n";
}

float calcularIngresosPeriodo(int fechaInicial, int fechaFinal) {
    float total = 0;
    for (int i = 0; i < (int)ventas.size(); i++) {
        int f = fechaComoNumero(ventas[i].dia, ventas[i].mes, ventas[i].anio);
        if (f >= fechaInicial && f <= fechaFinal) {
            total += ventas[i].total;
        }
    }
    return total;
}

void mostrarIngresosPeriodo(int fechaInicial, int fechaFinal) {
    if (fechaInicial > fechaFinal) {
        cout << "[AVISO] La fecha inicial no puede ser posterior a la fecha final.\n";
        return;
    }
    cout << "\n--- INGRESOS POR PERIODO ---\n";
    cout << "Monto del periodo: Bs. " << calcularIngresosPeriodo(fechaInicial, fechaFinal) << "\n";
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

void mostrarMenu() {
    cout << "========== SISTEMA NEXSTOCK ==========\n";
    cout << "1.  Registrar producto\n";
    cout << "2.  Listar productos\n";
    cout << "3.  Buscar producto\n";
    cout << "4.  Modificar producto\n";
    cout << "5.  Eliminar producto\n";
    cout << "6.  Registrar venta\n";
    cout << "7.  Listar ventas\n";
    cout << "8.  Valor total del inventario\n";
    cout << "9.  Productos con bajo stock\n";
    cout << "10. Ingresos totales por ventas\n";
    cout << "11. Producto mas vendido\n";
    cout << "12. Reponer stock\n";
    cout << "13. Ingresos por periodo\n";
    cout << "14. Ingresos por mes\n";
    cout << "0.  Salir\n";
    cout << "======================================\n";
}

void ejecutarOpcion(int opcion) {
    switch (opcion) {
        case 1: {
            Producto p = ingresarProducto();
            agregarProducto(p);
            break;
        }
        case 2:
            mostrarProductos();
            break;
        case 3: {
            int codigo = leerEntero("\nCodigo del producto: ", 1);
            consultarProducto(codigo);
            break;
        }
        case 4: {
            int codigo;
            char nombre[30];
            float precio;
            ingresarModificacion(codigo, nombre, precio);
            modificarProducto(codigo, nombre, precio);
            break;
        }
        case 5: {
            int codigo;
            bool confirmado;
            ingresarEliminacion(codigo, confirmado);
            eliminarProducto(codigo, confirmado);
            break;
        }
        case 6: {
            int codigo, cantidad, dia, mes, anio;
            ingresarVenta(codigo, cantidad, dia, mes, anio);
            registrarVenta(codigo, cantidad, dia, mes, anio);
            break;
        }
        case 7:
            mostrarVentas();
            break;
        case 8:
            mostrarValorInventario();
            break;
        case 9: {
            int limite = leerEntero("\nUmbral de stock: ", 0);
            mostrarStockBajo(limite);
            break;
        }
        case 10:
            mostrarIngresosTotales();
            break;
        case 11:
            mostrarMasVendido();
            break;
        case 12: {
            int codigo, unidades;
            ingresarReposicion(codigo, unidades);
            reponerStock(codigo, unidades);
            break;
        }
        case 13: {
            int d1, m1, a1, d2, m2, a2;
            cout << "\nFecha inicial:\n";
            leerFecha(d1, m1, a1);
            cout << "Fecha final:\n";
            leerFecha(d2, m2, a2);
            mostrarIngresosPeriodo(fechaComoNumero(d1, m1, a1), fechaComoNumero(d2, m2, a2));
            break;
        }
        case 14: {
            int anio = leerEntero("\nAnio: ", 2000);
            mostrarIngresosPorMes(anio);
            break;
        }
        case 0:
            break;
        default:
            cout << "[AVISO] Opcion incorrecta.\n";
            break;
    }
}

void menuPrincipal() {
    int opcion;
    for (;;) {
        system("cls");
        mostrarMenu();
        opcion = leerEntero("\nSeleccione una opcion: ", 0);
        if (opcion == 0) {
            break;
        }
        ejecutarOpcion(opcion);
        pausa();
    }
}

int main() {
    cargarProductos();
    cargarVentas();
    pausa();
    menuPrincipal();
    guardarProductos();
    guardarVentas();
    pausa();
    return 0;
}