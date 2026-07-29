#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROC 5
#define PROGRAM_LEN 8

// intrucciones posibles
#define ICALC       0   // calculo
#define IPUTMEM     1   // poner un valor en memoria
#define IGETMEM     2   // recuperar un valor de memoria
#define ILOGIC      3   // operacion logica
#define IIO         4   // operacion de I/O bloqueante
#define IEND        99  // finalizacion de programa

// programas
#define PROG_1  ICALC, ICALC, ILOGIC, IPUTMEM, IIO, ICALC, ICALC, IEND
#define PROG_2  ICALC, ILOGIC, ILOGIC, ICALC, IGETMEM, ICALC, ICALC, IEND
#define PROG_3  ICALC, ICALC, ILOGIC, IPUTMEM, ICALC, ICALC, ICALC, IEND
#define PROG_4  ICALC, ILOGIC, ILOGIC, IPUTMEM, IGETMEM, ICALC, ICALC, IEND
#define PROG_5  ICALC, ICALC, ILOGIC, IPUTMEM, IGETMEM, IPUTMEM, ILOGIC, IEND

// estados
#define RUNNING     1
#define NOT_RUNNING 0
#define ENDED   2

void pcbinit();
void pcbprint();
void run();

// conjunto de procesos a gestionar, cada uno con un maximo de instrucciones cada uno
int progs[MAX_PROC][PROGRAM_LEN] = {{PROG_1}, {PROG_2}, {PROG_3}, {PROG_4}, {PROG_5}};

// bloque de control de procesos
typedef struct {
    int id;
    int state;
    int pc;
    int code[PROGRAM_LEN];
} pcb;

// cola de procesos
pcb cola[MAX_PROC];

// inicializar cola
void pcbinit() {
    int n;
    for (n = 0; n < MAX_PROC; n++) {
        cola[n].id = n+100;
        cola[n].state = NOT_RUNNING;
        cola[n].pc = 0;
        // cargo instrucciones de procesos
        memcpy(&cola[n].code, &progs[n][0], sizeof(int)*PROGRAM_LEN);
    }
}

// imprimir cola
void pcbprint() {
    int n;
    for (n = 0; n < MAX_PROC; n++) {
        printf("Posicion %d: %d\n", n, cola[n].id);
    }
}

// ejecutar planificador de procesos
void run() {
    int actual = 0;
    int terminados = 0;
    int quantum = 3;

    while (terminados < MAX_PROC) {
        printf("=====================================\n");
        pcb *p = &cola[actual];

        if (p->state == ENDED) {
            actual = (actual + 1) % MAX_PROC;
            continue;
        }

        printf("\nEjectuando proceso %d\n", p -> id);
        p -> state = RUNNING;

        for (int q = 0; q < quantum; q++) {
            int instruccion = p -> code[p -> pc];
            switch (instruccion)
            {
            case ICALC:
                printf(" CALC\n");
                p -> pc++;
                break;
            
            case IPUTMEM:
                printf(" PUTMEM\n");
                p -> pc++;
                break;
            
            case IGETMEM:
                printf(" GETMEM\n");
                p -> pc++;
                break;

            case ILOGIC:
                printf(" LOGIC\n");
                p -> pc++;
                break;

            case IIO:
                printf(" I/O -> cede CPU\n");
                p -> pc++;
                q = quantum;
                break;

            case IEND:
                printf(" END\n");
                p -> state = ENDED;
                terminados++;
                q = quantum;
                break;
           }
        }
        p -> state = NOT_RUNNING;
        actual = (actual + 1) % MAX_PROC;
    }
}

// programa principal
int main(void) {
    pcbinit();
    pcbprint();
    run();
    pcbprint();
    return 0;
}
// fin del programa
