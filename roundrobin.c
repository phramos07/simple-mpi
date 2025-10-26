#include <mpi.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

void round_robin(int pid, int numProcessos)
{
    // O processo mantem registro do valor recebido pelo anterior
    // e do proprio valor gerado aleatoriamente
    long int valor, valor_prev;

    // O pid para o qual o processo enviará a mensagem
    int pid_next = (pid + 1) % numProcessos;

    // o pid do processo do qual receberá a mensagem
    int pid_prev = pid == 0 ? numProcessos - 1 : pid - 1;
    
    // Status da mensagem
    MPI_Status status;

    // Geração do valor aleatório
    srandom(time(NULL) + pid);
    valor = random() / (RAND_MAX / 100);
    printf("PID %d: Valor gerado é: %ld\n", pid, valor);

    // se o processo for par, ele envia para o próximo e depois recebe do anterior
    if (pid % 2 == 0) {
        printf("PID %d: enviando valor %ld para PID %d\n", pid, valor,
            pid_next);
        MPI_Send((void *)&valor, 1, MPI_LONG, pid_next,
                1, MPI_COMM_WORLD);

        printf("PID %d: recebendo valor de PID %d\n", pid, pid_prev);
        MPI_Recv((void *)&valor_prev, 1, MPI_LONG, pid_prev,
                1, MPI_COMM_WORLD, &status);

    // se o processo for ímpar, ele recebe do anterior e depois envia para o próximo
    } else {
        printf("PID %d: recebendo valor de PID %d\n", pid, pid_prev);
        MPI_Recv((void *)&valor_prev, 1, MPI_LONG,
                pid_prev, 1, MPI_COMM_WORLD, &status);

        printf("PID %d: enviando valor %ld para PID %d\n", pid, valor,
            pid_next);
        MPI_Send((void *)&valor, 1, MPI_LONG, pid_next,
                1, MPI_COMM_WORLD);
    }

    printf("PID %d: Gerou %ld, e recebeu: %ld\n", pid, valor, valor_prev);
}

int main (int argc, char **argv)
{
    int num_procs;
    int rank;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    printf("PID %d: Iniciando (numero de processos=%d)\n", rank, num_procs);
    round_robin(rank, num_procs);
    printf("PID %d: Finalizando\n", rank);

    MPI_Finalize();
}