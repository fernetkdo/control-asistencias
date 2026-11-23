#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

//DEFINIR ACCIONES DE WINDOWS O LINUX
#ifdef _WIN32
#define LIMPIAR "cls"
#else
#define LIMPIAR "clear"
#endif

#define MAX_ALUMNOS 55
#define MAX_CLASES 100
// #define MAX_MATERIAS 6
// #define ARCHIVO coso.csv

// VARIABLES GLOBALES 
char nombre[100], profesor[100];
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

// MODULO ALTAS
// ALTA DE MATERIA
// ALTA DE ALUMNO
// MODULO BAJAS
// BAJA DE MATERIA
void BajaMateria(void)
{
    int confi = 0;
    printf("Dar de baja una materia\n");
    printf("Materia: %s\n", nombre);
    printf("Se BORRARÁN los datos de la materia, los %d alumnos registrados y las %d sesiones de asistencia.\n", numAlumnos, clasesImpartidas);
    printf("esta acción no se puede deshacer\n");
    printf("¿Confirmas? (1 = Borrar todo, 2 = No, cancelar): ");
    scanf("%d", &confi);
    while (getchar() != '\n');

    if (confi == 1)
    {
        strcpy(nombre, "");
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
        printf("Materia eliminada exitosamente\n");
    }
    else
    {
        printf("Operación cancelada. No se eliminó ningún dato.\n");
    }
}

// BAJA DE ALUMNO

// MENU CAMBIOS
void cambio(void) 
{
    printf("================ REGISTRO CAMBIOS ================\n");
    printf(" 1. Dar de alta (alumno o materia)\n");
    printf(" 2. Dar de baja (alumno o materia)\n");
    printf(" 0. Volver al menú principal\n");
    int c = -1; 
    scanf("%d", &c); 
    while (getchar() != '\n');
    {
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
                    // datosAsignatura();
                    materiaLista = 1;
                }
                Pausa("Presiona ENTER para volver al menú...");
            }
            if (da == 2) {
                system(LIMPIAR);
                if (!materiaLista) 
                {
                    printf("ERROR: primero da de alta la materia\n");
                } else if (clasesImpartidas > 0) 
                {
                    printf("ERROR: ya hay sesiones registradas y la lista de alumnos no puede cambiar.\n");
                } else {
                    // SolicitarDatosAlumnos();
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
            {
                if (db == 1) 
                {
                    system(LIMPIAR);
                    if (!ListAlumCompleto) 
                    {
                        printf("ERROR: no hay alumnos registrados.\n");
                    }
                    else 
                    {
                        // bajaAlumno();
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
    }
}


// MODULO PRINCIPAL
int main(void) 
{
    int M1, confirmar;
    do
    {
        printf("================ SISTEMA DE INASISTENCIAS ================\n");
        //printf(" Materias registradas: %d de %d \n", numMaterias, MAX_MATERIAS);
        if (numMaterias > 0)
        {
            printf(" Materia actual: %s | Alumnos registrados: %d\n", nombres, numAlumnos);
        }else
        {
            printf(" Materia actual: (ninguna).\n");
            printf("------------------------------------------------\n");
            printf(" 1. Registrar cambios (altas y bajas)\n");
            printf(" 2. Asistencias\n");
            printf(" 3. Generar reporte de asistencias\n");
            printf(" 0. Salir\n");
            printf("================================================\n");
            printf("Ingrese una opción: ");
        }
        scanf("%d", &M1);
        system(LIMPIAR);
        switch (M1)
        {
            case 1:
                cambio();
                break;
            case 2:
                if(materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                }else
                {
                    if(ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                        
                    }else
                    {
                        if (clasesImpartidas >= totalClases)
                        {
                            printf("ERROR: ya registraste las %d clase del semestre/n", totalClases);
                        }else
                        {
                            // MODULO RegistrarAsistencia();
                        }
                    }
                }
                // system("cls"); PRUEBA
                break;
            case 3:
                if(materiaLista == false)
                {
                    printf("ERROR: primero da de alta la materia.\n");
                }else
                {
                    if(ListAlumCompleto == false)
                    {
                        printf("ERROR: no hay alumnos registrados, dalos de alta.\n");
                        
                    }else
                    {
                        if(clasesImpartidas == 0)
                        {
                            printf("ERROR: No se ha registrado ninguna clase");
                        }else
                        {
                            // ReporteAsistencias();
                        }
                    }
                }
                break;
            case 0:
                printf("Seguro que deseas salir? (1 = Si, salir / 0 = no, volver al menú): ");
                scanf("%d", &confirmar);
                if(confirmar != 1)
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