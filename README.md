# Sistema de Control de Asistencias (PC_04)

Programa en C, de consola, para llevar el control de asistencias de **una materia y su grupo de alumnos**. Calcula el porcentaje de asistencia, las faltas restantes y genera avisos para alumnos y profesor. Los datos se guardan en un archivo `asistencias.csv` que se abre con Excel.

Es la versión en C del pseudocódigo `PROYECTO_TERMINADO.psc` (PSeInt).

## Contenido del repositorio

| Archivo | Descripción |
|---|---|
| `registroasistencia-1.c` | Todo el programa |
| `PROYECTO_TERMINADO.psc` | Pseudocódigo original (referencia) |
| `README.md` | Este documento |

`asistencias.csv` se creará al usar el programa y no se sube al repositorio (está en `.gitignore`).

## Compilar y ejecutar

Se necesita un compilador de C (gcc).

```
gcc asistencias.c -o asistencias -lm
./asistencias
```

En Windows, en lugar de `./asistencias` se usa `asistencias.exe`.

## Menú principal

```
1. Registrar cambios (altas y bajas)
2. Asistencias
3. Generar reporte de asistencias
0. Salir
```

### 1. Registrar cambios

**Altas**
- **Alta de materia:** nombre, profesor, días por semana, horas por día y total de clases del semestre.
- **Alta de alumnos del grupo:** número de alumnos, y por cada uno su número de cuenta y nombre completo.

**Bajas**
- **Baja de alumno:** se busca por número de cuenta y pide confirmación. Se borran sus asistencias y faltas, y los demás alumnos se recorren en la lista.
- **Baja de materia:** borra la materia, los alumnos y todas las sesiones. No se puede deshacer y pide confirmación.

### 2. Asistencias

Registra la asistencia de **una clase**: para cada alumno se captura `1` (asistió) o `0` (faltó). Al final muestra cuántos asistieron y cuántos faltaron, y pregunta si se guarda o se descarta.

### 3. Reportes

- **Reporte para el alumno:** se consulta con el número de cuenta. Muestra clases impartidas, asistencias, faltas acumuladas, porcentaje actual, margen de faltas, historial de sesiones y su notificación.
- **Reporte para el profesor:** muestra el estado de todos los alumnos y una lista de los que requieren aviso.

## Reglas y validaciones

| Dato | Regla |
|---|---|
| Nombre de materia y de profesor | No pueden estar vacíos |
| Días por semana | Entre 1 y 6 |
| Horas por día | Entre 1 y 4 |
| Total de clases | Entre 1 y 100 |
| Alumnos en el grupo | Entre 1 y 50 |
| Número de cuenta | Exactamente 9 dígitos y sin repetirse |
| Asistencia mínima | 80 % |

**Faltas máximas permitidas** = parte entera de `total de clases × (100 − 80) / 100`.
Ejemplo: con 32 clases, el máximo es 6 faltas.

**Restricciones de orden:**
- Primero se da de alta la materia y después los alumnos.
- Con clases ya registradas no se puede volver a dar de alta la materia ni cambiar la lista de alumnos.
- No se pueden registrar más clases que el total del semestre.
- Los reportes requieren materia, alumnos y al menos una clase registrada.

## Notificaciones

Se calculan con el **margen** de faltas (`faltas máximas − faltas del alumno`):

| Situación | Aviso al alumno | Aviso al profesor |
|---|---|---|
| Faltas mayores al máximo | `[SIN DERECHO - NP]` | `[AVISO URGENTE - NP]` |
| Margen de 1 falta o menos | `[¡ALERTA DE RIESGO!]` | `[¡AVISO!]` |
| Resto | `[ESTADO REGULAR]` | `[REGULAR]` |

## Guardado en Excel

PENDIENTE

## Organización del código

`registroasistencia-1.c` estará dividido en secciones con comentarios `// MODULO ...`:


Los datos (materia, alumnos, faltas y registro de asistencia) son variables globales al inicio del archivo.

## Trabajo en equipo

Cada integrante se encarga de una o más secciones y edita solo esa parte del archivo, para evitar conflictos.
PENDIENTE

Flujo de trabajo con Git:

```
git pull                      # antes de empezar
# ... editar su sección ...
git add asistencias.c
git commit -m "qué hice"
git push
```

Si `git push` falla porque hay cambios nuevos, hacer `git pull` y volver a `git push`.
