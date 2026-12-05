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
#define MAXN 100 // Maximo de letras para el nombre (99 letras + '\0' de fin de texto)
#define MAXC 11 // Se da espacio de sobra para que fgets NO recorte si escriben de mas

// VARIABLES GLOBALES 
char nombre[MAXN], profesor[MAXN], materia[MAXN];
int dias, horas, totalClases, faltasMax, numAlumnos, clasesImpartidas;
int numMaterias = 0;  // pendiente para las 6 materias
double minimo = 80;
bool materiaLista, ListAlumCompleto;
 
char cuentas[MAX_ALUMNOS + 1][MAXC], nombres[MAX_ALUMNOS + 1][MAXN];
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

// FUNCIONES PARA REGISTRAR ALUMNOS 
// Funcion que pide y valida el numero de cuenta
void pedirCuenta(char cuenta[][MAXC], int idx)
{   bool error; //Dice si hubo algun error al escribir (true = repetir o sea que hubo error)

    do{ 
        error= false;  // Al iniciar cada intento se entiende que no hay errores
        
        printf("Ingrese el numero de cuenta: ");
        // fgets lee texto desde el teclado (stdin = entrada estandar)
        // Lee maximo MAXC - 1 caracteres, al final agrega automaticamente \0
        fgets(cuenta[idx],MAXC,stdin);
        // strlen cuenta cuantos caracteres tiene la cadena sin contar el \0
        size_t len = strlen(cuenta[idx]);
        // Si el ultimo caracter es '\n', significa que todo cupo en el arreglo
        if (len > 0 && cuenta[idx][len - 1] == '\n') {  //Reemplaza el /n por un \0
            cuenta[idx][len - 1] = '\0';
        } else {     // Si NO termino en \n, quedo basura pendiente en el teclado
            int c;
            // Lee y desecha todo lo que sobro hasta encontrar el \n
            while ((c = getchar()) != '\n' && c != EOF) {
            }   
        }
        //Revisar que no este vacio o solo haya espacios
        bool tieneAlgo = false;
        for (int j=0; cuenta[idx][j] != '\0'; j++)
        {
             // Si encontramos al menos un caracter que NO sea espacio ni tabulador, no esta vacio
            if (cuenta[idx][j] != ' ' && cuenta[idx][j] != '\t' && cuenta[idx][j] != '\n') { //Aqui solo checa que no este vacio
            tieneAlgo = true;
            }
        }
        if (!tieneAlgo){ //Aquí se detecto
            printf("El numero de cuenta del alumno o alumna no puede estar vacio, intentelo de nuevo\n");   
            error =true; 
        }
        //Revisar que tenga exactamente 9 caracteres
        // Usamos 'else if' para no mostrar este error si ya se sabe que está vacio
        else if (strlen(cuenta[idx]) != 9) {
            printf("El numero de cuenta debe contener 9 caracteres numericos\n");
            error = true;
        }    
    //Revisar que la cuenta no este repetida  
    // Comparamos la cuenta actual (idx) contra todas las registradas antes (0 hasta idx-1) 
        for (int conta=1; conta<idx; conta++)
        {
            // strcmp compara dos textos, si devuelve 0 (son iguales)
            if (strcmp(cuenta[conta], cuenta[idx]) == 0)
            {
                printf("Ese numero de cuenta ya esta registrado\n");
                error = true;
            }
        }    
    } while (error); // Si hay error, vuelve a pedir el numero de cuenta
}

//Pide y valida el nombre del alumno
void pedirNom(char nomAlu[][MAXN], int idx) {
    bool error;

    do {
        error = false;

        printf("Ingrese el nombre del alumno o alumna (sin acentos) :\t");
        fgets(nomAlu[idx], MAXN, stdin); //Lee hasta 99 caracteres desde el teclado (stdin)

        size_t len = strlen(nomAlu[idx]);
        
        // Limpieza del salto de linea \n o del exceso de caracteres 
        if (len > 0 && nomAlu[idx][len - 1] == '\n') {
            // Si el ultimo caracter es \n, si cupo completo solo lo borramos
            nomAlu[idx][len - 1] = '\0';
        } else {
            // Si NO termino en '\n', quedo basura pendiente en el teclado:
            // limpiamos hasta encontrar el '\n' del Enter.
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
        }

        //Revisar que no este vacio o solo con espacios/tabs
        bool noVacios= false;
        for (int k = 0; nomAlu[idx][k] != '\0'; k++) {
            if (nomAlu[idx][k] != ' ' && nomAlu[idx][k] != '\t' && nomAlu[idx][k] != '\n') {
                noVacios = true;
            }
        }

        if (!noVacios) {
            printf("El nombre del alumno o alumna no puede estar vacio, intentelo de nuevo\n");
            error = true;
        }

        //Revisar que solo tenga letras/espacios
        bool soloLetras = false;
        for (int i = 0; nomAlu[idx][i] != '\0'; i++) {
            // isalpha verifica si es letra. Si NO es letra y tampoco es espacio, es invalido.
            if (!isalpha((unsigned char)nomAlu[idx][i]) && nomAlu[idx][i] != ' ') {
                soloLetras = true;
            }
        }

        if (soloLetras) {
            printf("El nombre solo puede contener letras y espacios, intentelo de nuevo\n");
            error = true;
        }

    } while (error);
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
int solicitarDatosAlu(int nalu)
{
    printf("\n====== REGISTRAR ALUMNOS Y/O ALUMNAS DEL GRUPO ======\n");
    for (int i = 1; i <= nalu; i++)
    {
        printf("\n--- Alumno %d de %d ---\n", i, nalu);
        pedirCuenta(cuentas, i);
        pedirNom(nombres, i);
        listas[i] = i;
        faltas[i] = 0;
        for (int j = 0; j <= MAX_CLASES; j++) registro[i][j] = 0;
    }
    printf("\nSe registraron %d alumnos/alumnas.\n", nalu);
    return nalu;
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
    int i, j, pos, confi; // pos guarda la posición del alumno q se va a borrar
    char cuentaBuscada[100]; //guarda el número de cuenta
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
    pos = BuscarAlumno(numAlumnos, cuentaBuscada); //Compara la cuenta ingresada con las registradas
    if (pos == 0)
    {
        printf("ERROR: No se encontró ningún alumno con ese número de cuenta.\n");
    }
    else
    {
        printf("Se eliminará el alumnx: %s (No. %d). \n", nombres[pos], listas[pos]);
        printf("Se borrarán sus asistencias y sus %d falta(s) registrada(s).\n", faltas[pos]);  
        confi = pedirRango("Confirmas? (1=Dar de baja, 2=No, cancelar): ", 1, 2); //PedirRango repite la pregunta hasta que el usuario escriba 1 o 2.
        if (confi == 1)
        {
            for (i = pos; i <= numAlumnos - 1; i++) // Sobreescribe al alumno en la posición anterior
            {
                strcpy(cuentas[i], cuentas[i + 1]); //strcpy copia un texto sobre otro
                strcpy(nombres[i], nombres[i + 1]);
                faltas[i] = faltas[i + 1]; //Pasa las faltas del siguiente alumno
                listas[i] = i; // Renumera al alumno en su nueva posición
                for (j = 1; j <= clasesImpartidas; j++) //Este ciclo copia todas las asistencias para q se conserve el historial
                {
                    registro[i][j] = registro[i + 1][j];
                }
            }
            numAlumnos--; //Baja el total de alumnos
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
    int nalu; //Cantidad de alumnos que el usuario quiere registrar 
    int lista_alu = 0;   // Contador de alumnos ya registrados
    int i=0;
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
                
                if (lista_alu < MAX_ALUMNOS)
                {
                    nalu = pedirRango("Numero de alumnos a registrar (1 a 55): ", 1, MAX_ALUMNOS);
                    numAlumnos = solicitarDatosAlu(nalu);
                    ListAlumCompleto = true;
                } 
                else 
                {
                    printf("\n[!] Se a alcanzado el límite máximo de alumnos (60)\n");
                }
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

// MODULO REGISTRO DE ASISTENCIAS
void RegistrarAsistencia(void)
{
    int numclase, asist, falt, estado, i, gu; // asist y falt-> contadores de cuantos asistieron o faltaron
    // estado-> guarda la respuesta de un alumno (1 o 0)
    // gu-> guarda el usuario que quiere guardar o quitar.
    int temp[MAX_ALUMNOS + 1]; 
 
    // valores iniciales:
    numclase= clasesImpartidas+1;
    asist=0;
     falt=0;
      printf("REGISTRO DE ASISTENCIA: CLASE %d DE %d\n ", numclase, totalClases);
      printf("1= asistio, 0= faltó\n");
 
    // Aquí pasa la lista:
    for (i=1; i<= numAlumnos; i++)
    {
        
        printf ("No. %d - %s",  listas[i], nombres[i]);
        estado= pedirRango("->", 0, 1); // muestra la pregunta y si el numero es diferente de 1 o 0, vuelve a preguntar
        temp[i]= estado; // guarda la respuesta en el arreglo temporal
        if (estado == 1)
        {
            asist++;
        }
        else
        {
            falt++;
        }
    }
    printf ("\nAsistieron %d y faltaron %d.\n", asist, falt);
    gu= pedirRango("Quieres guardar los cambios? 1= si, guardar / 0= No, descartar y volver al menu: ", 0, 1);
    if (gu==1) //Se guardan los datos si confirmó
    {
      for(i=1; i<= numAlumnos; i++)
        {
            registro[i][numclase] = temp[i]; // Se pasan los datos guardados del arreglo temporal "temp" a la tabla definitiva de asistencias y faltas, donde registro es una matriz
            if (temp[i] == 0)
            {
                faltas[i]++; // Le suma una falta
            }
        }
        clasesImpartidas = numclase;
        printf("Cambios guardados, %d de %d clases registradas\n", clasesImpartidas, totalClases); 
    }
    else
    {
        printf("No se guardo ningun dato\n");
    }
}


// MODULO GENERAR REPORTE DE ASISTENCIAS
void ReporteAsistencias(void)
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

                    printf("No. %d | No. de Cuenta: %s | %s\n", listas[i], cuentas[i], nombres[i]);
                    printf(" Asistencias: %d / %d (%.2f%%) | Faltas: %d/%d | Margen: %d\n", asistencias, clasesImpartidas, porcentaje, faltas[i], faltasMax, margen);
                    printf("\t\tEstado: %s\n", obtenerNotificacion(faltas[i], faltasMax, 2));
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
                            RegistrarAsistencia();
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
                            ReporteAsistencias();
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
