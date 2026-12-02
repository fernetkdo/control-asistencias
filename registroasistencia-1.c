#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>

//DEFINIR ACCIONES DE WINDOWS O LINUX
#ifdef _WIN32
#define LIMPIAR "cls"
#else
#define LIMPIAR "clear"
#endif

#define MAX_ALUMNOS 55
#define MAX_CLASES 100
#define MAX_MATERIAS 6
// #define ARCHIVO coso.csv

// VARIABLES GLOBALES 
char nombre[100], profesor[100], materia[100];
int dias, horas, totalClases, faltasMax, numAlumnos, clasesImpartidas;
int numMaterias = 0;  // pendiente para las 6 materias
double minimo = 80;
bool materiaLista, ListAlumCompleto;
 
char cuentas[MAX_ALUMNOS + 1][20], nombres[MAX_ALUMNOS + 1][100];
int listas[MAX_ALUMNOS + 1], faltas[MAX_ALUMNOS + 1];
int registro[MAX_ALUMNOS + 1][MAX_CLASES + 1];

// FUNCIONES PERTINENTES (ENTRADA Y SALIDA DE DATOS, VALIDACION Y PAUSA)
void leerTexto(char *destino) 
{
    scanf(" %99[^\n]", destino);
}

void Pausa(const char *mensaje) 
{
    printf("\n%s\n", mensaje);
    getchar();
}

// Pide un entero dentro de un rango, repite hasta que sea valido
int pedirRango(const char *pregunta, int min, int max) 
{
    int v;
    do 
    {
        printf("%s", pregunta);
        v = -1; scanf("%d", &v); while (getchar() != '\n');
        if (v < min || v > max)
        {
            printf("Valor no válido. Debe ser un número entero entre %d y %d.\n", min, max);
        }
    } while (v < min || v > max);
    return v;
}

bool noVacios(char texto[]) 
{
    if (strlen(texto) == 0) { //Aqui solo checa que no este vacio
        return false;
    } 
    return true;
}

bool soloLetras(char texto[]) 
{ 
    for (int i = 0; texto[i] != '\0'; i++) { //revisa cada caracter ingresado hasta llegar al final
        if (!isalpha((unsigned char)texto[i]) && texto[i] != ' ') { //si No es una letra o espacio 
            return false; //encontro algo inválido
        }    
    } 
    return true; //todo el texto es válido 
}

// FUNCIONES PARA CÁLCULOS
int calcularFaltasMaximas(int total, double min) 
{
    return (int)(total * (100 - min) / 100);
}

// Devuelve la posicion (1..cantidad) del alumno o 0 si no existe
int BuscarAlumno(int cantidad, const char *cuentaBuscada) 
{
    for (int i = cantidad; i >= 1; i--)
        if (strcmp(cuentas[i], cuentaBuscada) == 0) return i;
    return 0;
}

double CalcularPorcentaje(int asistencias, int clases) 
{
    return round(((asistencias * 100.0) / clases) * 100) / 100;
}

int calcularMargen(int fMax, int faltasAlumno) 
{
    return fMax - faltasAlumno;
}

// MODULO ALTAS
// ALTA DE MATERIA
void AltaMateria(void) 
{
    printf("===== Alta de materia =====\n");
    printf("Ingrese los datos solicitados y presiona ENTER\n");

    do {
        printf("Nombre de la materia:\n ");
        fgets(materia, sizeof(materia), stdin); //guarda el nombre de la materia
        materia[strcspn(materia, "\n")] = '\0'; //cuenta caracteres hasta encontrar un salto de linea reemplaza con \0
        
        if (!noVacios(materia)) { //si esta vacio te dice
            printf("El nombre de la materia no puede estar vacio, intentelo de nuevo\n");
        } else if (!soloLetras(materia)) { //si hay numeros ps tmb dice que no
            printf("Error el nombre solo debe contener letras\n");
        }
    } while (!noVacios(materia) || !soloLetras(materia));
    
    do {
        printf("Nombre del profesor:\n ");
        fgets(profesor, sizeof(profesor), stdin);
        profesor[strcspn(profesor, "\n")] = '\0';
        
        if (!noVacios(profesor)) { 
            printf("El nombre del profesor no puede estar vacio, intentelo de nuevo\n");
        } else if (!soloLetras(profesor)) { 
            printf("Error el nombre solo debe contener letras\n");
        }
    } while (!noVacios(profesor) || !soloLetras(profesor));
    
    do {
        printf("Días asignados a la semana (entre 1 y 6) \n"); 
        dias = 0;
        scanf("%d", &dias);
        while (getchar() != '\n');
        if (dias <= 0 || dias > 6) { //que sean dias positivos y menores a 6
            printf("Valor no válido, debe ser un número ENTERO entre 1 y 6\n");
        }
    } while (dias <= 0 || dias > 6);
    
    do {
        printf("Horas por día (entre 1 y 4):\n ");
        horas = 0;
        scanf("%d", &horas);
        while (getchar() != '\n');
        if (horas <= 0 || horas > 4) { //que sean positivas y menores a 4
            printf("Valor no válido, debe ser un número ENTERO entre 1 y 4\n");  
        }
    } while (horas <= 0 || horas > 4);
    
    do {
        printf("Total de clases del semestre\n");
        printf("Ejemplo: 2 días x 16 semanas= 32 clases\n");
        printf("Total clases (entre 1 y 100): \n");
        totalClases = 0;
        scanf("%d", &totalClases);
        while (getchar() != '\n');
        if (totalClases <= 0 || totalClases > 100) {
            printf("Valor no válido, debe ser un número ENTERO entre 1 y 100\n");
        }
    } while (totalClases <= 0 || totalClases > 100);
    
    faltasMax = calcularFaltasMaximas(totalClases, minimo); //idk si lo pusieron, pero aqui se debería llamar a la función
    printf("--- Materia registrada exitosamente--- \n");
    printf("Materia: %s\n", materia);
    printf("Profesor: %s\n", profesor);
    printf("Horario: %d dia(s) por semana, %d hora(s) por dia\n", dias, horas);
    printf("Total de clases: %d\n", totalClases);
    printf("Asistencia mínima: %.2f\n", minimo);
    printf("Faltas máximas permitidas: %i\n", faltasMax);
    printf("Datos guardados\n");
    numMaterias = numMaterias + 1;
}

// ALTA DE ALUMNO
void SolicitarDatosAlumnos(void) 
{
    char cuenta[100];
    int valido;
    printf("============ REGISTRAR ALUMNOS DEL GRUPO ============\n");
    numAlumnos = pedirRango("¿Cuántos alumnos tiene el grupo? (entre 1 y 50): ", 1, MAX_ALUMNOS);
    for (int i = 1; i <= numAlumnos; i++) 
    {
        printf("\n--- Alumno %d de %d ---\n", i, numAlumnos);
        listas[i] = i;
        do {
            valido = 1;
            printf("Número de cuenta (exactamente 9 dígitos, sin espacios): ");
            leerTexto(cuenta);
            if (strlen(cuenta) != 9) 
            {
                printf("El número de cuenta debe tener exactamente 9 dígitos.\n");
                valido = 0;
            } else if (BuscarAlumno(i - 1, cuenta) != 0) 
            {
                printf("Ese número de cuenta ya está registrado.\n");
                valido = 0;
            }
        } while (!valido);
        strcpy(cuentas[i], cuenta);
        printf("Nombre completo: ");
        leerTexto(nombres[i]);
        faltas[i] = 0;
    }
    while (getchar() != '\n');
    printf("\nSe registraron %d alumnos dados de alta.\n", numAlumnos);
}

// MODULO BAJAS
// BAJA DE MATERIA
void BajaMateria(void)
{
    int confi = 0;
    printf("Dar de baja una materia\n");
    printf("Materia: %s\n", materia);
    printf("Se BORRARÁN los datos de la materia, los %d alumnos registrados y las %d sesiones de asistencia.\n", numAlumnos, clasesImpartidas);
    printf("esta acción no se puede deshacer\n");
    printf("¿Confirmas? (1 = Borrar todo, 2 = No, cancelar): ");
    scanf("%d", &confi);
    while (getchar() != '\n');

    if (confi == 1)
    {
        strcpy(materia, "");
        strcpy(profesor, "");
        dias = 0;
        horas = 0;
        totalClases = 0;
        faltasMax = 0;
        numAlumnos = 0;
        clasesImpartidas = 0;
        minimo = 80;
        materiaLista = false;
        ListAlumCompleto = false;
        numMaterias = numMaterias - 1;
        printf("Materia eliminada exitosamente\n");
    }
    else
    {
        printf("Operación cancelada. No se eliminó ningún dato.\n");
    }
}

// BAJA DE ALUMNO
void bajaAlumno(void)
{
    int i, j, pos, confi;
    char cuentaBuscada[100];
    printf("Dar de baja a un alumno\n");
    printf("Alumnos registrados\n");
    for (i = 1; i <= numAlumnos; i++)
    {
        printf("No. %d | No, de cuenta: %s | %s\n", listas[i], cuentas[i], nombres[i]);
    }
    printf("\n");
    printf("Ingresa el número de cuenta del alumno a dar de baja: ");
    leerTexto(cuentaBuscada);
    while (getchar() != '\n'); // Borra el enter
    pos = BuscarAlumno(numAlumnos, cuentaBuscada);
    if (pos == 0)
    {
        printf("ERROR: No se encontró ningún alumno con ese número de cuenta.\n");
    }
    else
    {
        printf("Se eliminará el alumnx: %s (No. %d). \n", nombres[pos], listas[pos]);
        printf("Se borrarán sus asistencias y sus %d falta(s) registrada(s).\n", faltas[pos]);  
        confi = pedirRango("Confirmas? (1=Dar de baja, 2=No, cancelar): ", 1, 2);
        if (confi == 1)
        {
            for (i = pos; i <= numAlumnos - 1; i++)
            {
                strcpy(cuentas[i], cuentas[i + 1]);
                strcpy(nombres[i], nombres[i + 1]);
                faltas[i] = faltas[i + 1];
                listas[i] = i;
                for (j = 1; j <= clasesImpartidas; j++)
                {
                    registro[i][j] = registro[i + 1][j];
                }
            }
            numAlumnos--;
            printf("Alumno eliminado exitosamente, alumnos restantes: %d\n", numAlumnos);
            if (numAlumnos == 0)
            {
                ListAlumCompleto = false;
                clasesImpartidas = 0;
                printf("Ya no quedan alumnos registrados, se eliminaron las clases, da de alta el grupo nuevamente\n");
            }
        }
        else
        {
            printf("Operación cancelada. No se eliminó ningún dato.\n");
        }
    }
}

// MENU CAMBIOS
void cambio(void) 
{
    int c = -1; 
    printf("================ REGISTRO CAMBIOS ================\n");
    printf(" 1. Dar de alta (alumno o materia)\n");
    printf(" 2. Dar de baja (alumno o materia)\n");
    printf(" 0. Volver al menú principal\n");
    
    scanf("%d", &c); 
    while (getchar() != '\n');
    
    if (c == 1) 
    {
        printf("\n 1. Dar de alta la materia\n");
        printf(" 2. Dar de alta a los alumnos del grupo\n");
        printf(" 0. Volver al menú principal\n");
        int da = -1; 
        scanf("%d", &da); while (getchar() != '\n');
        if (da == 1) 
        {
            system(LIMPIAR);
            if (clasesImpartidas > 0) 
            {
                printf("ERROR: ya hay %d clases registrada(s).\n", clasesImpartidas);
            } else 
            {
                AltaMateria();
                materiaLista = 1;
            }
            Pausa("Presiona ENTER para volver al menú...");
        }
        if (da == 2) 
        {
            system(LIMPIAR);
            if (!materiaLista) 
            {
                printf("ERROR: primero da de alta la materia\n");
            } else if (clasesImpartidas > 0) 
            {
                printf("ERROR: ya hay sesiones registradas y la lista de alumnos no puede cambiar.\n");
            } else 
            {
                SolicitarDatosAlumnos();
                ListAlumCompleto = 1;
            }
            Pausa("Presiona ENTER para volver al menú...");
        }
    }

    if (c == 2) 
    {
        printf("\n 1. Dar de baja a un alumno\n");
        printf(" 2. Dar de baja la materia\n");
        printf(" 0. Volver al menú principal\n");
        int db = -1; 
        scanf("%d", &db); 
        while (getchar() != '\n');
        
        if (db == 1) 
        {
            system(LIMPIAR);
            if (!ListAlumCompleto) 
            {
                printf("ERROR: no hay alumnos registrados.\n");
            }
            else 
            {
                bajaAlumno();
            }
            Pausa("Presiona ENTER para volver al menú...");
        }
        if (db == 2) 
        {
            system(LIMPIAR);
            if (!materiaLista) 
            {
                printf("ERROR: no hay una materia registrada.\n");
            }
            else 
            {
                BajaMateria();
            }
            Pausa("Presiona ENTER para volver al menú...");
        }
    }
}

//MODULO GENERAR NOTIFICACION
const char *obtenerNotificacion(int faltasAlumno, int faltasMax, int destinatario)
{
    const char *aviso;
    int margen;

    margen = calcularMargen(faltasMax, faltasAlumno);

    if (faltasAlumno > faltasMax) {
        if (destinatario == 1) {
            aviso = "[SIN DERECHO - NP] Has superado el limite de faltas";
        } else {
            aviso = "[AVISO URGENTE - NP] El alumno excedio el limite de faltas";
        }
    } else {
        if (margen <= 1) {
            if (destinatario == 1) {
                aviso = "[ALERTA DE RIESGO!] Estas en el limite de inasistencias";
            } else {
                aviso = "[AVISO!] Alumno a punto de exceder el limite de inasistencias. Avisar en clase";
            }
        } else {
            if (destinatario == 1) {
                aviso = "[ESTADO REGULAR] Cumples con el porcentaje de asistencia requerido";
            } else {
                aviso = "[REGULAR] Asistencia dentro de lo normal";
            }
        }
    }

    return aviso;
}

// MODULO GENERAR REPORTE DE ASISTENCIAS
void reporteAsistencias(char nombre[], char profesor[], int dias, int horas, int totalClases, double minimo, int faltasMax, char cuentas[][20], char nombres[][100], int listas[], int faltas[], int registro[][MAX_CLASES + 1], int numAlumnos, int clasesImpartidas)
{
    int op, i, j, pos, asistencias, margen, alertasProf;
    float porcentaje;
    char cuentaBuscada[20];
    
    do {
        system(LIMPIAR);
        printf("================ REPORTE DE ASISTENCIAS ================\n");
        printf("1. Reporte y Notificacion para el Alumno\n");
        printf("2. Reporte de Materia y Notificaciones para el Profesor\n");
        printf("0. Volver al Menu Principal\n");
        printf("========================================================\n");
        printf("Opcion: ");
        scanf("%d", &op);
        while (getchar() != '\n');

        switch (op) {
            case 0:
                printf("Regresando al menu principal\n");
                Pausa("Presiona Enter para volver al menu...");
                break;

            case 1:
                system(LIMPIAR);
                printf("================ CONSULTA Y NOTIFICACION AL ALUMNO ================\n");
                printf("Ingresa el Numero de Cuenta: ");
                scanf("%19s", cuentaBuscada);
                while (getchar() != '\n');

                pos = BuscarAlumno(numAlumnos, cuentaBuscada);

                if (pos == 0) {
                    printf("ERROR: No se encontro el numero de cuenta\n");
                } else {
                    asistencias = clasesImpartidas - faltas[pos];
                    porcentaje = CalcularPorcentaje(asistencias, clasesImpartidas);
                    margen = calcularMargen(faltasMax, faltas[pos]);

                    printf("\nAlumno: %s (No.Lista: %d | No. de Cuenta: %s)\n", nombres[pos], listas[pos], cuentas[pos]);
                    printf("Materia: %s | Profesor: %s\n", nombre, profesor);
                    printf("===================================================================\n");
                    printf("Clases Impartidas: %d de %d\n", clasesImpartidas, totalClases);
                    printf("Asistencias Registradas: %d\n", asistencias);
                    printf("Faltas Acumuladas: %d de %d Permitidas\n", faltas[pos], faltasMax);
                    printf("Porcentaje Actual: %.2f%% (Minimo requerido: %.2f%%)\n", porcentaje, minimo);

                    if (margen >= 0) {
                        printf("Margen de Faltas: Te quedan %d falta/s disponible/s\n", margen);
                    } else {
                        printf("Margen de Faltas: 0 (Excedido por %d falta/s)\n", faltas[pos] - faltasMax);
                    } 

                    printf("Historial de Sesiones (1=Asistio, 0=Falto):");
                    for (j = 1; j <= clasesImpartidas; j++) {
                        printf("[%d:%d]", j, registro[pos][j]);
                    }                       
                    printf("\n===================================================================\n");
                    printf("Notificacion al Alumno\n");
                    printf("-> %s\n", obtenerNotificacion(faltas[pos], faltasMax, 1));   
                }
                Pausa("Presiona Enter para volver al submenu...");
                break;   
            case 2:
                system(LIMPIAR);
                printf("================ REPORTE DE MATERIA(PROFESOR) ================\n");
                printf("Materia: %s | Profesor: %s\n", nombre, profesor);
                printf("Horario: %d dia(s)/semana , %d hora(s)/dia\n", dias, horas);
                printf("Sesiones: %d de %d impartidas | Limite de Faltas: %d (%.2f%% min.)\n", clasesImpartidas, totalClases, faltasMax, minimo);
                printf("========================================================\n");    

                alertasProf = 0;
                for (i = 1; i <= numAlumnos; i++) {
                    asistencias = clasesImpartidas - faltas[i];
                    porcentaje = CalcularPorcentaje(asistencias, clasesImpartidas);
                    margen = calcularMargen(faltasMax, faltas[i]);

                    printf("========================================================\n"); 

                    if (margen <= 1) {
                        alertasProf = alertasProf + 1;
                    } 
                }
                printf("================ REPORTE NOTIFICACIONES PROFESOR ================\n");
                if (alertasProf == 0) {
                    printf("Ningun Alumno ha excedido ni esta a punto de exceder el limite de faltas\n");
                } else {
                    printf("ATENCION: hay %d alumno(s) que requieren aviso:\n", alertasProf);
                    for (i = 1; i <= numAlumnos; i++) {
                        margen = calcularMargen(faltasMax, faltas[i]);
                        if (margen <= 1) {
                            printf("* %s (No. de Cuenta: %s)  -> %s\n", nombres[i], cuentas[i], obtenerNotificacion(faltas[i], faltasMax, 2));
                        }  
                    }
                }
                Pausa("Presiona Enter para volver al submenu...");
                break;
            default:  
                printf("ERROR: Ingresa un valor valido\n");
                Pausa("Presiona Enter para volver al submenu...");
                break;     
        }    
    } while (op != 0);
}

// MODULO PRINCIPAL
int main(void) 
{
    int M1, confirmar;
    do
    {
        printf("================ SISTEMA DE INASISTENCIAS ================\n");
        printf(" Materias registradas: %d de %d \n", numMaterias, MAX_MATERIAS);
        if (numMaterias > 0)
        {
            printf(" Materia actual: %s | Alumnos registrados: %d\n", materia, numAlumnos);
        } else
        {
            printf(" Materia actual: (ninguna).\n");
        }
        printf("------------------------------------------------\n");
        printf(" 1. Registrar cambios (altas y bajas)\n");
        printf(" 2. Asistencias\n");
        printf(" 3. Generar reporte de asistencias\n");
        printf(" 0. Salir\n");
        printf("================================================\n");
        printf("Ingrese una opción: ");
        scanf("%d", &M1);
        while (getchar() != '\n');
        system(LIMPIAR);
        switch (M1)
        {
            case 1:
                cambio();
                break;
            case 2:
                if (materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                } else
                {
                    if (ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                    } else
                    {
                        if (clasesImpartidas >= totalClases)
                        {
                            printf("ERROR: ya registraste las %d clase del semestre\n", totalClases);
                        } else
                        {
                            // MODULO RegistrarAsistencia();
                        }
                    }
                }
                break;
            case 3:
                if (materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                } else
                {
                    if (ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                    } else
                    {
                        if (clasesImpartidas == 0)
                        {
                            printf("ERROR: No se ha registrado ninguna clase\n");
                        } else
                        {
                            // ReporteAsistencias();
                        }
                    }
                }
                break;
            case 4:
                break;  
            case 0:
                printf("Seguro que deseas salir? (1 = Si, salir / 0 = no, volver al menú): ");
                scanf("%d", &confirmar);
                while (getchar() != '\n');
                if (confirmar != 1)
                {
                    M1 = -1;
                }
                break;
            default:
                printf("Opción inválida. Intente nuevamente.\n");
        }
    } while (M1 != 0);

    return 0;
}