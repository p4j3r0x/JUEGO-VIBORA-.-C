#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>//_GETCH();
#include <windows.h>
#include <stdbool.h>

//lib para menu
#include <string.h>

//MACROS
#define Alt 28
#define Anc 60
#define N 100
//colores
#define ROJO "\033[31m"
#define VERDE "\033[32m"
#define AZUL "\033[34m"
#define RESET "\033[0m"
#define AMARILLO "\033[33m"
//CUERPO vibora
typedef struct {
    int x, y;
    int modx, mody;
    char imagen;
} Viborita;
//CUERPO fruta
typedef struct {
    int x, y;
} frt;

Viborita vibora[N];
frt fruta;

int pierde, puntos;

void ocultar_cursor() {
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.bVisible = FALSE;
    info.dwSize = 1;
    SetConsoleCursorInfo(consoleHandle, &info);
}
//FUNCIONES/PROCEDIMIENTOS
void mostrar_titulo();
void inicio(int *tama, char mapa[Alt][Anc]);
void Intro_mapa(char mapa[Alt][Anc]);
void Intro_datos(char mapa[Alt][Anc], int tama);
void draw(char mapa[Alt][Anc]);
void mover_vibora(int *tama, char mapa[Alt][Anc]);
void actualizar_posicion(int *tama);
void input(char mapa[Alt][Anc], int *tam, int *muerto);
//menu
void menu();
//COLOR 
void establecerColor(const char* color) {
    printf("%s", color);
}
//PUNTOS
void guardar_ptos(int puntos);
//SONIDOS 
void Sonpierde();
void SonidoInicio();
void printGameOver();


/////////////////////////////MENU
// Estructura para un nodo de la lista enlazada
typedef struct Nodo {
    char opcion[50];
    struct Nodo* siguiente;
} Nodo;

// Función para crear un nuevo nodo
Nodo* crearNodo(const char* texto) {
    Nodo* nuevoNodo = (Nodo*)malloc(sizeof(Nodo));
    if (nuevoNodo == NULL) {
        printf("Error: No se pudo asignar memoria.\n");
        exit(1);
    }
    strcpy(nuevoNodo->opcion, texto); /*se usa strcpy para copiar el texto de la opción 
    proporcionada a la cadena de caracteres opcion del nodo. Esta función se encuentra en la 
    librería string.h, y su propósito es copiar una cadena de caracteres de un lugar a otro.
    */
    nuevoNodo->siguiente = NULL;
    return nuevoNodo;
}

// Función para insertar un nodo al final de la lista
Nodo* insertarFinal(Nodo* cabeza, const char* texto) {
    Nodo* nuevoNodo = crearNodo(texto);
    if (cabeza == NULL) {
        return nuevoNodo;
    }
    Nodo* temp = cabeza;
    while (temp->siguiente != NULL) {
        temp = temp->siguiente;
    }
    temp->siguiente = nuevoNodo;
    return cabeza;
}

// Función para imprimir las opciones de la lista
void imprimirOpciones(Nodo* cabeza) {
    int indice = 1;
    Nodo* temp = cabeza;
    
    printf("Opciones disponibles:\n");
    establecerColor(AMARILLO);
    while (temp != NULL) {
        printf("%d. %s\n", indice, temp->opcion);
        temp = temp->siguiente;
        indice++;
    }
    establecerColor(RESET);
}

// Función para obtener una opción por índice
char* obtenerOpcion(Nodo* cabeza, int indice) {
    int contador = 1;
    Nodo* temp = cabeza;
    while (temp != NULL) {
        if (contador == indice) {
            return temp->opcion;
        }
        temp = temp->siguiente;
        contador++;
    }
    return NULL; // Retorna NULL si el índice no es válido
}











////////////////////////////
int main() {
    int tama;
    char mapa[Alt][Anc];
    char tecla_usu;
    FILE *arch_puntaje;

    system("chcp 65001 > nul"); //Caracteres especiales
    ocultar_cursor(); //
    mostrar_titulo(); // Mostrar el título al inicio del juego
    SonidoInicio();
    inicio(&tama, mapa); // Inicia los elementos
    
    pierde = 0;
    puntos = 0;
    //////////////////////
    do {
        if (pierde == 0 && _kbhit()) { // Detectar tecla presionada
            int tecla = _getch();

            // Actualizar dirección según la tecla
            if (tecla == 72 && vibora[0].mody != 1) { // Arriba
                vibora[0].modx = 0;
                vibora[0].mody = -1;
            }
            if (tecla == 80 && vibora[0].mody != -1) { // Abajo
                vibora[0].modx = 0;
                vibora[0].mody = 1;
            }
            if (tecla == 75 && vibora[0].modx != 1) { // Izquierda
                vibora[0].modx = -1;
                vibora[0].mody = 0;
            }
            if (tecla == 77 && vibora[0].modx != -1) { // Derecha
                vibora[0].modx = 1;
                vibora[0].mody = 0;
            }
            // Salir si se presiona ESC
            if (tecla == 27) { // ESC
                pierde = 1;  // Marcar que el juego ha terminado
            }
        }

        mover_vibora(&tama, mapa); // Actualizar posición
        COORD cursorPos = {0, 0};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPos);  // Limpiar pantalla
        printf("Puntos: %d\n", puntos); // Mostrar puntos en tiempo real
        draw(mapa);               // Dibujar mapa actualizado
        Sleep(120); 
        input(mapa, &tama, &pierde);
    } while (pierde == 0);

    COORD cursorPos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPos); 
    system("cls");
    
      DWORD threadId;
    HANDLE soundThread = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Sonpierde, NULL, 0, &threadId);

    // Imprimir el mensaje "Sonpierde"
    printGameOver();

    // Esperar a que el hilo de sonido termine
    WaitForSingleObject(soundThread, INFINITE);
    CloseHandle(soundThread);

    //GUARDAR PUNTAJE RANKING
    guardar_ptos(puntos);
    system("cls");
    menu();

    return 0;
}

void guardar_ptos(int puntos) {
    char name[50];
    char tecla_usu;
    system("pause \n");
    system("cls");
    establecerColor(AMARILLO);
    printf("Si desea guardar puntaje presione 'S' o cualquier otra tecla para continuar. \n");
    establecerColor(RESET);
    tecla_usu=_getch();

    if (tecla_usu==83 || tecla_usu==115) {
        system("cls");
        printf("Ingrese su nombre (SIN ESPACIOS): ");
        scanf("%s", name);

        FILE *ranking = fopen("ranking-vibora.txt", "a");
        if (ranking) {
        fprintf(ranking, "%s %d\n", name, puntos);
        fclose(ranking);
        }
        establecerColor(VERDE);
        printf("\n¡PUNTAJE GUARDADO!\n");
        establecerColor(RESET);
        system("\n pause \n");
    } 
}




void mostrar_titulo() {
    COORD cursorPos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPos); BACKGROUND_BLUE;
    establecerColor(VERDE);
    printf("******************************\n");
    printf("*    JUEGO DE LA VIBORITA    *\n");
    printf("******************************\n\n");
    establecerColor(AZUL);
    printf("Controles:\n");

    printf("  Flecha arriba: Mover arriba\n");
    printf("  Flecha abajo: Mover abajo\n");
    printf("  Flecha izquierda: Mover izquierda\n");
    printf("  Flecha derecha: Mover derecha\n");
    establecerColor(RESET);
    printf("\nPresiona cualquier tecla para comenzar...\n");
    getch();
}

void inicio(int *tama, char mapa[Alt][Anc]) {
    int i;
    // Cabeza vibora 
    vibora[0].x = 15;
    vibora[0].y = 15;

    // Tama vibora 
    *tama = 3;

    // Fruta spawn
    srand(time(NULL));
    fruta.x = rand() % (Anc - 2) + 1;
    fruta.y = rand() % (Alt - 2) + 1;

    for (i = 0; i < *tama; i++) {
        vibora[i].modx = 1;
        vibora[i].mody = 0;
    }
    Intro_mapa(mapa);
    Intro_datos(mapa, *tama);
}
/////////////////////////////////////////////////////
// Creo el mapa
void Intro_mapa(char mapa[Alt][Anc]) {
    int i, j;
    for (i = 0; i < Alt; i++) {
        for (j = 0; j < Anc; j++) {
            if (i == 0 || i == Alt - 1) {
                mapa[i][j] = '-';
            } else if (j == 0 || j == Anc - 1) {
                mapa[i][j] = '|';
            } else {
                mapa[i][j] = ' ';
            }
        }
    }
}


// Introducir datos en la matriz mapa 
void Intro_datos(char mapa[Alt][Anc], int tama) {
    int i;

    for (i = 1; i < tama; i++) {
        vibora[i].x = vibora[i - 1].x - 1;
        vibora[i].y = vibora[i - 1].y;
        vibora[i].imagen = 'X';
    }
    vibora[0].imagen = 'O';
    for (i = 0; i < tama; i++) {
        mapa[vibora[i].y][vibora[i].x] = vibora[i].imagen;
    }
}


void mover_vibora(int *tama, char mapa[Alt][Anc]) {
    int i;

    // Limpiar posición anterior en el mapa
    for (i = 0; i < *tama; i++) {
        mapa[vibora[i].y][vibora[i].x] = ' ';
    }
    actualizar_posicion(tama); // Actualizar posiciones

    // Dibujar nueva posición de la vibora
    for (i = 0; i < *tama; i++) {
        mapa[vibora[i].y][vibora[i].x] = vibora[i].imagen;
    } 
}

void actualizar_posicion(int *tama) {
    int i;
    // Mover cuerpo de la vibora (de atrás hacia adelante)
    for (i = *tama - 1; i > 0; i--) {
        vibora[i].x = vibora[i - 1].x;
        vibora[i].y = vibora[i - 1].y;
    }
    // Mover cabeza
    vibora[0].x += vibora[0].modx;
    vibora[0].y += vibora[0].mody;
}


void input(char mapa[Alt][Anc], int *tama, int *muerto) {
    int i;

    // Perder al tocar los bordes
    if (vibora[0].x == 0 || vibora[0].x == Anc - 1 || vibora[0].y == 0 || vibora[0].y == Alt - 1) {
        pierde = 1;  
    }
    // Perder al tocarse a sí misma
    for (i = 1; i < *tama && pierde == 0; i++) {
        if (vibora[0].x == vibora[i].x && vibora[0].y == vibora[i].y) {
            pierde = 1;
        }
    }
    // Comer
    if (vibora[0].x == fruta.x && vibora[0].y == fruta.y) {
        (*tama)++;
        vibora[*tama - 1].imagen = 'X';
        puntos++;

        fruta.x = rand() % (Anc - 2) + 1;
        fruta.y = rand() % (Alt - 2) + 1;
    }
}

//crea comida
void draw(char mapa[Alt][Anc]) {
    for (int i = 0; i < Alt; i++) {
        for (int j = 0; j < Anc; j++) {
            if (i == fruta.y && j == fruta.x) {
                printf("𖦹"); // Usamos un símbolo Unicode
            } else {
                printf("%c", mapa[i][j]);
            }
        }
        printf("\n");
    }
}

//funcionamiento menu
// Menú interactivo
void menu() {
    char line[100]; //para guardar nombre usuario
    Nodo* lista = NULL;
    int opcion;
    char* seleccion = NULL;

    // Definir las opciones en la lista enlazada
    lista = insertarFinal(lista, "REINICIAR");
    lista = insertarFinal(lista, "RANKING");
    lista = insertarFinal(lista, "SALIR JUEGO");

    do {
        imprimirOpciones(lista); // Mostrar opciones al usuario
        printf("Seleccione una opcion: ");
        establecerColor(AMARILLO);
        scanf("%d", &opcion);
        establecerColor(RESET);


        seleccion = obtenerOpcion(lista, opcion);
        if (seleccion != NULL) {
            switch (opcion) {
                case 1: //reiniciar juego
                    system("cls");
                    printf("opcion 1 \n");  
                    main();
                    system("pause\n");      
                    return;
                case 2: //ranking
                    system("cls");
                    //muestra ranking
                    FILE *ranking = fopen("ranking-vibora.txt", "r");
                    if(ranking){
                        establecerColor(VERDE);
                        printf("NOMBRES/PUNTAJE:\n");
                        while (fgets(line, sizeof(line), ranking) != NULL) {
                            printf("%s", line); // Imprimir cada línea leída
                            }
                        printf(" \n");
                        establecerColor(RESET);
                    }else{
                        establecerColor(ROJO);
                        printf("¡NO EXISTE RANKING! \n");
                        establecerColor(RESET);
                    }
                    system("\n pause \n");
                    system("cls");

                    menu();
                    return;
                case 3: //salir juego
                    system("cls");
                    printf("\n Gracias por jugar!! Hasta luego.\n");
                    system("\n pause \n");
                    exit(0);  // Termina el programa
                    // Liberar memoria de la lista enlazada
                    Nodo* temp;
                    while (lista != NULL) {
                        temp = lista;
                        lista = lista->siguiente;
                        free(temp);
                    }
                    return;  // Salir del programa
                default:
                system("cls");
                    establecerColor(ROJO);
                    printf("Opcion no valida. Intente de nuevo.\n");
                    establecerColor(RESET);
                    break;
            }
        } else {
            system("cls");
            establecerColor(ROJO);
            printf("Opcion no valida. Intente de nuevo.\n");
            establecerColor(RESET);
        }
    } while (1);  // El bucle continuará hasta que se elija la opción 3 (Salir)
    
}






//Sonido cunado pierde
void Sonpierde() {
    Beep(600, 300);  
    Beep(550, 400);  
    Beep(500, 600);  
    Beep(450, 800);  
    Beep(400, 1000);
    Sleep(300);
}

//sonido de inicio de game
void SonidoInicio() {
    Beep(400, 300);  
    Beep(500, 300);  
    Beep(600, 300);   
}

// Pantalla cuando pierde
void printGameOver() {
    establecerColor(ROJO);
    const char *game_over[] = {
      "***************************************************************************",
      "*  GGGGGG   AAAAA   M     M   EEEEE       OOOOO   V   V   EEEEE   RRRRR   *",
      "*  G        A   A   MM   MM   E           O   O   V   V   E       R   R   *",
      "*  G GGGG   AAAAA   M M M M   EEEE        O   O   V   V   EEEEE   RRRRR   *",
      "*  G    G   A   A   M  M  M   E           O   O   V   V   E       R  R    *",
      "*   GGGG    A   A   M     M   EEEEE       OOOOO    VVV    EEEEE   R   R   *",
      "***************************************************************************",
    };


    // Imprime cada línea de texto con una pausa
    for (int i = 0; i < 7; i++) {
        printf("%s\n", game_over[i]);
        fflush(stdout);  // Asegura que el carácter se imprima inmediatamente
        Sleep(200);  // Pausa de 50 ms entre caracteres
        
    }
    printf("\n\n");
    establecerColor(RESET);
}