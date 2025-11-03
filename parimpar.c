#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    int inf, sup, stop;
    pid_t pid;
    int status;
    int ultimo_impar = 0;
    
    // Verificar que se pasen exactamente 3 parámetros
    if (argc != 4) {
        printf("Uso: %s inf sup stop\n", argv[0]);
        printf("Donde inf < stop < sup\n");
        return 1;
    }
    
    // Convertir los parámetros a enteros
    inf = atoi(argv[1]);
    sup = atoi(argv[2]);
    stop = atoi(argv[3]);
    
    // Verificar que se cumpla la condición inf < stop < sup
    if (!(inf < stop && stop < sup)) {
        printf("Error: Debe cumplirse que inf < stop < sup\n");
        printf("Valores recibidos: inf=%d, stop=%d, sup=%d\n", inf, sup, stop);
        return 1;
    }
    
    // Crear proceso hijo
    pid = fork();
    
    if (pid < 0) {
        // Error al crear el proceso hijo
        perror("Error en fork()");
        return 1;
    }
    else if (pid == 0) {
        // Código del proceso HIJO - genera números IMPARES
        printf("Proceso hijo y pid %d\n", getpid());
        
        // Comenzar desde inf si es impar, o desde inf+1 si es par
        int inicio = (inf % 2 == 0) ? inf + 1 : inf;
        
        for (int i = inicio; i <= sup; i += 2) {
            printf("%d\n", i);
            ultimo_impar = i;
        }
        
        // El hijo devuelve el último valor impreso más 100
        exit(ultimo_impar + 100);
    }
    else {
        // Código del proceso PADRE - genera números PARES
        printf("Proceso padre y pid %d\n", getpid());
        
        // Comenzar desde inf si es par, o desde inf+1 si es impar
        int inicio = (inf % 2 == 0) ? inf : inf + 1;
        
        // Primera parte: generar pares hasta stop (inclusive)
        int i;
        for (i = inicio; i <= stop; i += 2) {
            printf("%d\n", i);
        }
        
        // Esperar a que el hijo termine
        wait(&status);
        
        // Verificar si el hijo terminó normalmente y obtener el status
        if (WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            printf("Hijo terminado y valor status %d\n", exit_status);
        }
        
        // Segunda parte: continuar generando pares desde i en adelante
        for (; i <= sup; i += 2) {
            printf("%d\n", i);
        }
    }
    
    return 0;
}
