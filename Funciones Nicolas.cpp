//FUNCIONES NICOLAS
#include <iostream>
#include <fstream>
#include <vector>
#include <cstring>
#include <cstdlib>
using namespace std;

//-----------------------------------------------------------------------------------------------------------------------------
// CONSTANTES
const int MAX_PRODUCTOS = 100;
const int MAX_VENTAS = 500;

const int DIAS_MES[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

const char ARCHIVO_PRODUCTOS[] = "productos.dat";
const char ARCHIVO_VENTAS[] = "ventas.dat";
//-----------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------
// ESTRUCTURAS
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
//-----------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------
// FUNCION PARA PAUSAR LA PANTALLA
void pausa() {
    system("pause");
}

// MENU
void mostrarMenu() {
    cout << "\n========== SISTEMA NEXSTOCK ==========" << endl;
    cout << "1. Registrar producto" << endl;
    cout << "2. Listar productos" << endl;
    cout << "3. Buscar producto" << endl;
    cout << "4. Modificar producto" << endl;
    cout << "5. Eliminar producto" << endl;
    cout << "6. Registrar venta" << endl;
    cout << "7. Listar ventas" << endl;
    cout << "8. Valor total del inventario" << endl;
    cout << "9. Productos con bajo stock" << endl;
    cout << "10. Ingresos totales por ventas" << endl;
    cout << "11. Producto mas vendido" << endl;
    cout << "12. Reponer stock" << endl;
    cout << "13. Ingresos por periodo" << endl;
    cout << "14. Ingresos por mes" << endl;
    cout << "0. Salir" << endl;
    cout << "======================================" << endl;
    cout << "Seleccione una opcion: ";
}
//-----------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------
// FUNCIONES DE ARCHIVOS
void cargarProductos(vector<Producto>& productos) {
    ifstream archivo(ARCHIVO_PRODUCTOS, ios::binary);
    if (!archivo)
        return;
    Producto p;
    while (archivo.read((char*)&p, sizeof(Producto))) {
        if (productos.size() < MAX_PRODUCTOS)
            productos.push_back(p);
    }
    archivo.close();
}

void guardarProductos(vector<Producto>& productos) {
    ofstream archivo(ARCHIVO_PRODUCTOS, ios::binary | ios::trunc);
    for (int i = 0; i < productos.size(); i++)
        archivo.write((char*)&productos[i], sizeof(Producto));
    archivo.close();
}

void cargarVentas(vector<Venta>& ventas) {
    ifstream archivo(ARCHIVO_VENTAS, ios::binary);
    if (!archivo)
        return;
    Venta v;
    while (archivo.read((char*)&v, sizeof(Venta))) {
        if (ventas.size() < MAX_VENTAS)
            ventas.push_back(v);
    }
    archivo.close();
}

void guardarVentas(vector<Venta>& ventas) {
    ofstream archivo(ARCHIVO_VENTAS, ios::binary | ios::trunc);
    for (int i = 0; i < ventas.size(); i++)
        archivo.write((char*)&ventas[i], sizeof(Venta));

    archivo.close();
}
//-----------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------
// FUNCIONES COMPARTIDAS
int leerEntero(const char mensaje[], int minimo) {
    int valor;
    for (;;) {
        cout << mensaje; cin >> valor;
        if (valor >= minimo)
            break;
        else
            cout << "El valor debe ser mayor o igual a " << minimo << "." << endl;
    }
    return valor;
}

float leerReal(const char mensaje[]) {
    float valor;
    for (;;) {
        cout << mensaje; cin >> valor;
        if (valor > 0)
            break;
        else
            cout << "El valor debe ser mayor a cero." << endl;
    }
    return valor;
}

void leerTexto(const char mensaje[], char destino[], int tam) {
    for (;;){
        cout << mensaje; cin >> ws;
        cin.getline(destino, tam);
        if (destino[0] != '\0')
            break;
        else
            cout << "El texto no puede estar vacio." << endl;
    }
}

bool confirmarAccion(const char pregunta[]) {
    char respuesta;
    for (;;) {
        cout << pregunta << " (s/n): ";
        cin >> respuesta;
        if (respuesta == 's' || respuesta == 'S' || respuesta == 'n' || respuesta == 'N')
            break;
        else
            cout << "Respuesta no valida." << endl;
    }
    return respuesta == 's' || respuesta == 'S';
}

int buscarProducto(vector<Producto>& productos, int codigo) {
    for (int i = 0; i < productos.size(); i++) {
        if (productos[i].codigo == codigo)
            return i;
    }
    return -1;
}

bool existeCodigo(vector<Producto>& productos, int codigo) {
    return buscarProducto(productos, codigo) != -1;
}

void mostrarProducto(const Producto& p) {
    cout << "Codigo: " << p.codigo << endl;
    cout << "Nombre: " << p.nombre << endl;
    cout << "Precio: " << p.precio << endl;
    cout << "Stock: " << p.stock << endl;
}

int fechaComoNumero(int dia, int mes, int anio) {
    return anio * 10000 + mes * 100 + dia;
}
//-----------------------------------------------------------------------------------------------------------------------------

// OPCION 1: REGISTRAR PRODUCTO
Producto ingresarProducto(vector<Producto>& productos) {
    Producto p;
    cout << "\n===== REGISTRAR PRODUCTO =====" << endl;
    for (;;) {
        p.codigo = leerEntero("Codigo: ", 1);
        if (!existeCodigo(productos, p.codigo))
            break;
        cout << "Ese codigo ya esta registrado." << endl;
    }
    leerTexto("Nombre: ", p.nombre, 30);
    p.precio = leerReal("Precio en Bs: ");
    p.stock = leerEntero("Stock inicial: ", 0);
    return p;
}

void agregarProducto(vector<Producto>& productos, const Producto& p) {
    if (productos.size() >= MAX_PRODUCTOS) {
        cout << "Se alcanzo el maximo de productos." << endl;
        return;
    }
    productos.push_back(p);
    cout << "Producto registrado correctamente." << endl;
}

// OPCION 3: BUSCAR PRODUCTO
void consultarProducto(vector<Producto>& productos, int codigo) {
    int pos = buscarProducto(productos, codigo);
    if (pos == -1)
        cout << "Producto no encontrado." << endl;
    else
        mostrarProducto(productos[pos]);
}

// OPCION 5: ELIMINAR PRODUCTO
void ingresarEliminacion(int& codigo, bool& confirmado) {
    cout << "\n===== ELIMINAR PRODUCTO =====" << endl;
    codigo = leerEntero("Codigo del producto: ", 1);
    confirmado = confirmarAccion("Esta seguro de eliminar el producto?");
}

bool tieneVentas(vector<Venta>& ventas, int codigo) {
    for (int i = 0; i < ventas.size(); i++) {
        if (ventas[i].codigoProducto == codigo)
            return true;
    }
    return false;
}

void eliminarProducto(vector<Producto>& productos, vector<Venta>& ventas, int codigo, bool confirmado) {
    int pos = buscarProducto(productos, codigo);
    if (pos == -1) {
        cout << "Producto no encontrado." << endl;
        return;
    }
    if (!confirmado) {
        cout << "Se cancelo la eliminacion." << endl;
        return;
    }
    if (tieneVentas(ventas, codigo)) {
        cout << "No se puede eliminar: el producto tiene ventas registradas." << endl;
        return;
    }
    productos.erase(productos.begin() + pos);
    cout << "Producto eliminado correctamente." << endl;
}

// OPCION 7: LISTAR VENTAS
void mostrarVentas(vector<Venta>& ventas) {
    if (ventas.size() == 0) {
        cout << "No hay ventas registradas." << endl;
        return;
    }
    cout << "\nCOD. VENTA \t| COD. PRODUCTO \t\t| CANTIDAD \t\t| TOTAL \t\t| FECHA" << "\n";
    for (int i = 0; i < ventas.size(); i++){
        cout << ventas[i].codigoVenta << " | \t" << ventas[i].codigoProducto << " | \t\t" << ventas[i].cantidad << " | Bs. \t\t"
             << ventas[i].total << " | \t\t" << ventas[i].dia << "/" << ventas[i].mes << "/" << ventas[i].anio << "\n";
    }
}

// OPCION 9: PRODUCTOS CON BAJO STOCK
void mostrarStockBajo(vector<Producto>& productos, int limite) {
    int contador = 0;
    cout << "\nPRODUCTOS CON STOCK BAJO" << endl;
    for (int i = 0; i < productos.size(); i++) {
        if (productos[i].stock <= limite) {
            mostrarProducto(productos[i]);
            cout << "------------------------" << endl;
            contador++;
        }
    }
    if (contador == 0)
        cout << "No hay productos con stock igual o menor al limite." << endl;
}

// OPCION 11: PRODUCTO MAS VENDIDO
int calcularUnidadesVendidas(vector<Venta>& ventas, int codigo) {
    int total = 0;
    for (int i = 0; i < ventas.size(); i++) {
        if (ventas[i].codigoProducto == codigo)
            total += ventas[i].cantidad;
    }
    return total;
}

int buscarMasVendido(vector<Producto>& productos, vector<Venta>& ventas) {
    int mejor = -1;
    int maximo = 0;
    for (int i = 0; i < productos.size(); i++) {
        int unidades = calcularUnidadesVendidas(ventas, productos[i].codigo);
        if (unidades > maximo) {
            maximo = unidades;
            mejor = productos[i].codigo;
        }
    }
    return mejor;
}

void mostrarMasVendido(vector<Producto>& productos, vector<Venta>& ventas) {
    int codigo = buscarMasVendido(productos, ventas);
    if (codigo == -1) {
        cout << "Todavia no hay productos vendidos." << endl;
        return;
    }
    int pos = buscarProducto(productos, codigo);
    cout << "\nPRODUCTO MAS VENDIDO" << endl;
    mostrarProducto(productos[pos]);
    cout << "Unidades vendidas: " << calcularUnidadesVendidas(ventas, codigo) << endl;
}

// OPCION 13: INGRESOS POR PERIODO
float calcularIngresosPeriodo(vector<Venta>& ventas, int fechaInicial, int fechaFinal) {
    float total = 0;
    for (int i = 0; i < ventas.size(); i++) {
        int fecha = fechaComoNumero(ventas[i].dia,ventas[i].mes,ventas[i].anio);
        if (fecha >= fechaInicial && fecha <= fechaFinal)
            total += ventas[i].total;
    }
    return total;
}

void mostrarIngresosPeriodo(vector<Venta>& ventas, int fechaInicial, int fechaFinal) {
    if (fechaInicial > fechaFinal) {
        cout << "La fecha inicial no puede ser posterior a la fecha final." << endl;
        return;
    }
    cout << "Ingresos del periodo: Bs. " << calcularIngresosPeriodo(ventas, fechaInicial, fechaFinal) << endl;
}

// OPCION 0: GUARDAR Y SALIR
void guardarYSalir(vector<Producto>& productos, vector<Venta>& ventas) {
    guardarProductos(productos);
    guardarVentas(ventas);
    cout << "\nDatos guardados correctamente. Hasta luego." << endl;
}
//-----------------------------------------------------------------------------------------------------------------------------
