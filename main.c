#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define MAX_VEHICULOS 20

// ==========================================
// 1. ESTRUCTURA DE DATOS
// ==========================================

typedef struct {
    char placa[15];
    char propietario[50];
    char tipo[15];
    time_t horaEntrada;
} Vehiculo;


// ==========================================
// 2. VARIABLES GLOBALES
// ==========================================

Vehiculo vehiculos[MAX_VEHICULOS];
int totalVehiculos = 0;

HWND ventana;
HWND placa, propietario, tipo;
HWND lista, estado;

HWND pantalla1[4];
HWND pantalla2[9];
HWND pantalla3[5];

// Identificadores de botones
#define BTN_REGISTRAR 101
#define BTN_CONSULTAR 102
#define BTN_SALIR 103
#define BTN_GUARDAR 104
#define BTN_VOLVER 105
#define BTN_COBRAR 106

// Colores del sistema
HBRUSH fondoPrincipal;
HBRUSH fondoAzul;
HBRUSH fondoBlanco;

// ==========================================
// 3. FUNCION PARA CREAR CONTROLES
// ==========================================

HWND CrearControl(
    char clase[],
    char texto[],
    int id,
    int x, int y,
    int ancho, int alto,
    DWORD estilo
) {
    return CreateWindow(
        clase,
        texto,
        WS_CHILD | estilo,
        x, y, ancho, alto,
        ventana,
        (HMENU)(INT_PTR)id,
        GetModuleHandle(NULL),
        NULL
    );
}

// ==========================================
// 4. MOSTRAR LAS TRES INTERFACES
// ==========================================

void MostrarPantalla(int numero) {

    int i;

    // Mostrar u ocultar menu principal
    for(i = 0; i < 4; i++)
        ShowWindow(pantalla1[i],
            numero == 1 ? SW_SHOW : SW_HIDE);

    // Mostrar u ocultar registro
    for(i = 0; i < 9; i++)
        ShowWindow(pantalla2[i],
            numero == 2 ? SW_SHOW : SW_HIDE);

    // Mostrar u ocultar consulta
    for(i = 0; i < 5; i++)
        ShowWindow(pantalla3[i],
            numero == 3 ? SW_SHOW : SW_HIDE);

    // Actualizar lista de vehiculos
    if(numero == 3) {

        SendMessage(lista, LB_RESETCONTENT, 0, 0);

        for(i = 0; i < totalVehiculos; i++) {

            char texto[150];

            sprintf(texto, "%s | %s | %s",
                vehiculos[i].placa,
                vehiculos[i].propietario,
                vehiculos[i].tipo);

            SendMessage(lista, LB_ADDSTRING, 0,
                (LPARAM)texto);
        }

        char mensaje[100];

        sprintf(mensaje,
            "Espacios ocupados: %d / %d",
            totalVehiculos, MAX_VEHICULOS);

        SetWindowText(estado, mensaje);
    }
}

// ==========================================
// 5. REGISTRAR VEHICULOS
// ==========================================

void RegistrarVehiculo() {

    char p[15], nombre[50];
    char mensaje[200];

    GetWindowText(placa, p, sizeof(p));
    GetWindowText(propietario, nombre, sizeof(nombre));

    int seleccion = (int)SendMessage(
        tipo, CB_GETCURSEL, 0, 0);

    // Verificar campos vacios
    if(strlen(p) == 0 || strlen(nombre) == 0 ||
        seleccion == CB_ERR) {

        MessageBox(ventana,
            "Complete todos los campos.",
            "Advertencia",
            MB_OK | MB_ICONWARNING);

        return;
    }

    // Verificar capacidad
    if(totalVehiculos >= MAX_VEHICULOS) {

        MessageBox(ventana,
            "El parqueadero esta lleno.",
            "Aviso",
            MB_OK | MB_ICONWARNING);

        return;
    }

    // Verificar placas repetidas
    int i;

    for(i = 0; i < totalVehiculos; i++) {

        if(strcmp(vehiculos[i].placa, p) == 0) {

            MessageBox(ventana,
                "Este vehiculo ya esta registrado.",
                "Error",
                MB_OK | MB_ICONERROR);

            return;
        }
    }

    // Guardar informacion
    strcpy(vehiculos[totalVehiculos].placa, p);

    strcpy(vehiculos[totalVehiculos].propietario, nombre);

    if(seleccion == 0)
        strcpy(vehiculos[totalVehiculos].tipo, "Carro");
    else
        strcpy(vehiculos[totalVehiculos].tipo, "Moto");

    vehiculos[totalVehiculos].horaEntrada = time(NULL);

    totalVehiculos++;

    sprintf(mensaje,
        "Vehiculo registrado correctamente.\n"
        "Placa: %s", p);

    MessageBox(ventana, mensaje,
        "Registro exitoso",
        MB_OK | MB_ICONINFORMATION);

    // Limpiar campos
    SetWindowText(placa, "");
    SetWindowText(propietario, "");

    SendMessage(tipo, CB_SETCURSEL, 0, 0);
}

// ==========================================
// 6. COBRAR Y REGISTRAR SALIDA
// ==========================================

void CobrarVehiculo() {

    int seleccionado = (int)SendMessage(
        lista, LB_GETCURSEL, 0, 0);

    if(seleccionado == LB_ERR) {

        MessageBox(ventana,
            "Seleccione un vehiculo de la lista.",
            "Aviso",
            MB_OK | MB_ICONWARNING);

        return;
    }

    // Calcular tiempo estacionado
    time_t salida = time(NULL);

    double segundos = difftime(
        salida,
        vehiculos[seleccionado].horaEntrada);

    int horas = (int)(segundos / 3600);

    // Cobrar minimo una hora
    if(segundos > horas * 3600)
        horas++;

    if(horas < 1)
        horas = 1;

    // Tarifas
    int tarifa;

    if(strcmp(vehiculos[seleccionado].tipo, "Carro") == 0)
        tarifa = 5000;
    else
        tarifa = 3000;

    int pago = horas * tarifa;

    char mensaje[250];

    sprintf(mensaje,
        "Placa: %s\n"
        "Propietario: %s\n"
        "Tiempo: %d hora(s)\n"
        "Total a pagar: $%d\n\n"
        "Desea confirmar la salida?",
        vehiculos[seleccionado].placa,
        vehiculos[seleccionado].propietario,
        horas,
        pago);

    int respuesta = MessageBox(
        ventana,
        mensaje,
        "Cobro del parqueadero",
        MB_YESNO | MB_ICONQUESTION);

    if(respuesta == IDYES) {

        // Eliminar vehiculo de la lista
        int i;

        for(i = seleccionado; i < totalVehiculos - 1; i++) {
            vehiculos[i] = vehiculos[i + 1];
        }

        totalVehiculos--;

        MessageBox(ventana,
            "Salida registrada correctamente.",
            "Operacion exitosa",
            MB_OK | MB_ICONINFORMATION);

        MostrarPantalla(3);
    }
}

// ==========================================
// 7. CREAR LAS TRES INTERFACES
// ==========================================
void CrearInterfaces(void){

    // --------------------------------------
    // PANTALLA 1: MENU PRINCIPAL
    // --------------------------------------

    pantalla1[0] = CrearControl("STATIC",
        "PARKING SYSTEM",
        0, 130, 45, 450, 40, SS_CENTER);

    pantalla1[1] = CrearControl("BUTTON",
        "REGISTRAR VEHICULO",
        BTN_REGISTRAR,
        230, 130, 230, 45, 0);

    pantalla1[2] = CrearControl("BUTTON",
        "CONSULTAR Y COBRAR",
        BTN_CONSULTAR,
        230, 190, 230, 45, 0);

    pantalla1[3] = CrearControl("BUTTON",
        "SALIR DEL PROGRAMA",
        BTN_SALIR,
        230, 250, 230, 45, 0);


    // --------------------------------------
    // PANTALLA 2: REGISTRO DE VEHICULOS
    // --------------------------------------

    pantalla2[0] = CrearControl("STATIC",
        "REGISTRO DE VEHICULOS",
        0, 200, 35, 300, 35, SS_CENTER);

    pantalla2[1] = CrearControl("STATIC",
        "Placa:",
        0, 150, 105, 100, 25, 0);

    placa = pantalla2[2] = CrearControl("EDIT",
        "",
        0, 260, 105, 220, 25, WS_BORDER);

    pantalla2[3] = CrearControl("STATIC",
        "Propietario:",
        0, 150, 155, 100, 25, 0);

    propietario = pantalla2[4] = CrearControl("EDIT",
        "",
        0, 260, 155, 220, 25, WS_BORDER);

    pantalla2[5] = CrearControl("STATIC",
        "Tipo de vehiculo:",
        0, 150, 205, 110, 25, 0);

    tipo = pantalla2[6] = CrearControl("COMBOBOX",
        "",
        0, 260, 205, 220, 100,
        CBS_DROPDOWNLIST | WS_VSCROLL);

    SendMessage(tipo, CB_ADDSTRING, 0, (LPARAM)"Carro");
    SendMessage(tipo, CB_ADDSTRING, 0, (LPARAM)"Moto");
    SendMessage(tipo, CB_SETCURSEL, 0, 0);

    pantalla2[7] = CrearControl("BUTTON",
        "GUARDAR VEHICULO",
        BTN_GUARDAR,
        260, 260, 220, 40, 0);

    pantalla2[8] = CrearControl("BUTTON",
        "VOLVER AL MENU",
        BTN_VOLVER,
        260, 315, 220, 40, 0);


    // --------------------------------------
    // PANTALLA 3: CONSULTA Y COBRO
    // --------------------------------------

    pantalla3[0] = CrearControl("STATIC",
        "CONSULTA DE VEHICULOS",
        0, 200, 25, 300, 35, SS_CENTER);

    lista = pantalla3[1] = CrearControl("LISTBOX",
        "",
        0, 120, 85, 480, 180,
        WS_BORDER | WS_VSCROLL | LBS_NOTIFY);

    estado = pantalla3[2] = CrearControl("STATIC",
        "Espacios ocupados: 0 / 20",
        0, 150, 280, 420, 25, SS_CENTER);

    pantalla3[3] = CrearControl("BUTTON",
        "COBRAR Y REGISTRAR SALIDA",
        BTN_COBRAR,
        240, 325, 240, 40, 0);

    pantalla3[4] = CrearControl("BUTTON",
        "VOLVER AL MENU",
        BTN_VOLVER,
        240, 380, 240, 40, 0);

    // Mostrar solamente el menu principal
    MostrarPantalla(1);
}

// ==========================================
// 8. PROCEDIMIENTO DE LAS VENTANAS
// ==========================================

LRESULT CALLBACK Procedimiento(
    HWND hwnd,
    UINT mensaje,
    WPARAM wParam,
    LPARAM lParam) {

    switch(mensaje) {

        // Cambiar colores de los textos
        case WM_CTLCOLORSTATIC: {

            HDC hdc = (HDC)wParam;
            HWND control = (HWND)lParam;

            if(control == pantalla1[0] ||
                control == pantalla2[0] ||
                control == pantalla3[0]) {

                SetTextColor(hdc, RGB(255, 255, 255));
                SetBkColor(hdc, RGB(20, 55, 95));

                return (LRESULT)fondoAzul;
            }

            SetTextColor(hdc, RGB(35, 45, 60));
            SetBkColor(hdc, RGB(235, 242, 250));

            return (LRESULT)fondoPrincipal;
        }

        // Crear interfaces al iniciar
        case WM_CREATE:

            ventana = hwnd;

            CrearInterfaces();

            break;

        // Acciones de los botones
        case WM_COMMAND:

            switch(LOWORD(wParam)) {

                case BTN_REGISTRAR:

                    MostrarPantalla(2);

                    break;

                case BTN_CONSULTAR:

                    MostrarPantalla(3);

                    break;

                case BTN_GUARDAR:

                    RegistrarVehiculo();

                    break;

                case BTN_COBRAR:

                    CobrarVehiculo();

                    break;

                case BTN_VOLVER:

                    MostrarPantalla(1);

                    break;

                case BTN_SALIR:

                    DestroyWindow(hwnd);

                    break;
            }

            break;

        // Cerrar programa
        case WM_DESTROY:

            DeleteObject(fondoPrincipal);
            DeleteObject(fondoAzul);
            DeleteObject(fondoBlanco);

            PostQuitMessage(0);

            break;

        default:

            return DefWindowProc(
                hwnd, mensaje, wParam, lParam);
    }

    return 0;
}

// ==========================================
// 9. FUNCION PRINCIPAL
// ==========================================

int WINAPI WinMain(
    HINSTANCE instancia,
    HINSTANCE anterior,
    LPSTR argumentos,
    int mostrar) {

    (void)anterior;
    (void)argumentos;
    // Crear colores
    fondoPrincipal = CreateSolidBrush(
        RGB(235, 242, 250));

    fondoAzul = CreateSolidBrush(
        RGB(20, 55, 95));

    fondoBlanco = CreateSolidBrush(
        RGB(255, 255, 255));

    // Registrar clase de ventana
    WNDCLASS wc = {0};

    wc.lpfnWndProc = Procedimiento;
    wc.hInstance = instancia;
    wc.lpszClassName = "Parqueadero";
    wc.hbrBackground = fondoPrincipal;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    // Crear ventana principal
    HWND hwnd = CreateWindow(
        "Parqueadero",
        "PARKING SYSTEM - Gestion de Parqueadero",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        700,
        520,
        NULL,
        NULL,
        instancia,
        NULL);

    if(hwnd == NULL)
        return 0;

    // Mostrar ventana
    ShowWindow(hwnd, mostrar);
    UpdateWindow(hwnd);

    // Ciclo principal
    MSG msg;

    while(GetMessage(&msg, NULL, 0, 0)) {

        TranslateMessage(&msg);

        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}