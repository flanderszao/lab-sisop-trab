/*
 * sector_read.c - Gerador de Carga e Avaliacao do Escalonador SSTF
 * Laboratorio de Sistemas Operacionais - PUCRS
 *
 * Baseado no esqueleto fornecido: https://github.com/miguelxvr/sstf-iosched-skeleton
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define BUFFER_LENGTH 512
#define DISK_SZ 1073741824 /* 1 GB */
#define DEFAULT_FORKS 8
#define READS_PER_PROCESS 10

/* 50 setores do conjunto de teste oficial da especificacao do TP2 */
static const unsigned long trace_50_sectors[50] = {
	1261960, 689984, 64968, 994448, 1603288, 1867480, 349528, 968120, 415624, 722632,
	1913536, 1331304, 140544, 1561288, 1629256, 1040136, 47272, 448320, 1933696, 1350016,
	1653904, 169880, 1061512, 749616, 478432, 1978192, 1383664, 792632, 197520, 1703504,
	1121120, 1736912, 1133936, 232664, 553800, 847248, 1428072, 2008512, 0, 494056,
	1458928, 854608, 286384, 1771728, 1160664, 584152, 1509152, 1251800, 296120, 891896
};

void configure_system(void) {
	printf("[sector_read] Configurando parametros de fila e cache...\n");
	system("echo 3 > /proc/sys/vm/drop_caches");
	system("echo 2 > /sys/block/sdb/queue/nomerges 2>/dev/null");
	system("echo 4 > /sys/block/sdb/queue/max_sectors_kb 2>/dev/null");
	system("echo 0 > /sys/block/sdb/queue/read_ahead_kb 2>/dev/null");
}

/* Modo 1: Execucao do Trace de 50 setores do professor */
void run_trace_test(void) {
	int fd, i;
	char buf[BUFFER_LENGTH];

	printf("\n[sector_read] === Executando Trace Oficial de 50 Setores ===\n");
	fd = open("/dev/sdb", O_RDWR);
	if (fd < 0) {
		perror("Falha ao abrir /dev/sdb");
		return;
	}

	for (i = 0; i < 50; i++) {
		unsigned long sector = trace_50_sectors[i];
		off_t offset = (off_t)sector * 512;
		lseek(fd, offset, SEEK_SET);
		read(fd, buf, 100);
	}

	close(fd);
	printf("[sector_read] 50 requisicoes de leitura disparadas em /dev/sdb.\n");
}

/* Modo 2: Execucao Concorrente com fork() (Ambiente Multiprogramado) */
void run_stress_test(int num_forks) {
	int i, fd;
	char buf[BUFFER_LENGTH];
	pid_t pid;

	printf("\n[sector_read] === Executando Teste Concorrente com %d forks ===\n", num_forks);

	for (i = 0; i < num_forks; i++) {
		pid = fork();
		if (pid == 0) {
			/* Processo filho */
			srand(getpid());
			fd = open("/dev/sdb", O_RDWR);
			if (fd < 0) {
				perror("Falha ao abrir /dev/sdb no processo filho");
				exit(1);
			}

			for (int j = 0; j < READS_PER_PROCESS; j++) {
				unsigned int pos = (rand() % (DISK_SZ >> 9));
				lseek(fd, (off_t)pos * 512, SEEK_SET);
				read(fd, buf, 100);
			}

			close(fd);
			exit(0);
		}
	}

	/* Processo pai aguarda todos os filhos */
	while (wait(NULL) > 0);
	printf("[sector_read] Carga concorrente concluida com sucesso.\n");
}

int main(int argc, char **argv) {
	printf("============================================================\n");
	printf("   SECTOR_READ: Gerador de I/O para Escalonador SSTF        \n");
	printf("   Laboratorio de Sistemas Operacionais - PUCRS             \n");
	printf("============================================================\n");

	configure_system();

	if (argc > 1 && strcmp(argv[1], "trace") == 0) {
		run_trace_test();
	} else if (argc > 1 && strcmp(argv[1], "stress") == 0) {
		run_stress_test(DEFAULT_FORKS);
	} else {
		/* Executa ambos por padrao: trace e stress */
		run_trace_test();
		run_stress_test(4);
	}

	printf("\n[sector_read] Concluido! Verifique a ordem via dmesg:\n");
	printf("  dmesg | grep '\\[SSTF\\]'\n");
	printf("============================================================\n");

	return 0;
}
