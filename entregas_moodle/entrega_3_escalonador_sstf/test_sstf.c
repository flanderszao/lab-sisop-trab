#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>

#define SECTOR_SIZE 512
#define DEFAULT_DEVICE "/dev/sdb"

static const unsigned long test_sectors[] = { 1000, 100, 800, 200, 700, 300, 900, 400 };
#define NUM_TEST_SECTORS (sizeof(test_sectors) / sizeof(test_sectors[0]))

void print_scheduler(void) {
	FILE *f = fopen("/sys/block/sdb/queue/scheduler", "r");
	if (f) {
		char line[128];
		if (fgets(line, sizeof(line), f)) {
			printf("[test_sstf] Escalonador atual em /dev/sdb: %s", line);
		}
		fclose(f);
	}
}

int main(int argc, char **argv) {
	const char *device_path = (argc > 1) ? argv[1] : DEFAULT_DEVICE;
	int fd;
	char *buffer;
	int ret;
	size_t i;

	printf("=====================================================\n");
	printf("   TESTE DO ESCALONADOR SSTF / NOOP NO DISCO RAW    \n");
	printf("=====================================================\n");
	print_scheduler();

	/* Alocação de buffer alinhado em 512 bytes para compatibilidade com O_DIRECT */
	ret = posix_memalign((void **)&buffer, SECTOR_SIZE, SECTOR_SIZE);
	if (ret != 0 || !buffer) {
		perror("Falha ao alocar buffer alinhado");
		return 1;
	}
	memset(buffer, 'S', SECTOR_SIZE);

	/* Tenta abrir com O_DIRECT | O_RDWR | O_SYNC */
	fd = open(device_path, O_RDWR | O_SYNC);
	if (fd < 0) {
		fprintf(stderr, "Erro ao abrir %s: %s\n", device_path, strerror(errno));
		free(buffer);
		return 1;
	}

	printf("\n[test_sstf] Disparando sequencia de requisicoes desordenadas...\n");
	printf("[test_sstf] Ordem solicitada (setores): ");
	for (i = 0; i < NUM_TEST_SECTORS; i++) {
		printf("%lu ", test_sectors[i]);
	}
	printf("\n\n");

	for (i = 0; i < NUM_TEST_SECTORS; i++) {
		off_t offset = (off_t)test_sectors[i] * SECTOR_SIZE;
		snprintf(buffer, SECTOR_SIZE, "Dados do setor %lu - Teste SSTF Lab SisOp\n", test_sectors[i]);

		if (lseek(fd, offset, SEEK_SET) == (off_t)-1) {
			fprintf(stderr, "Erro de lseek para setor %lu: %s\n", test_sectors[i], strerror(errno));
			continue;
		}

		ssize_t written = write(fd, buffer, SECTOR_SIZE);
		if (written < 0) {
			fprintf(stderr, "Erro ao escrever no setor %lu: %s\n", test_sectors[i], strerror(errno));
		} else {
			printf("  -> Escrita solicitada: Setor %lu (offset %lld bytes)\n", test_sectors[i], (long long)offset);
		}
	}

	fsync(fd);
	close(fd);
	free(buffer);

	printf("\n[test_sstf] Gravacoes concluidas com sucesso!\n");
	printf("[test_sstf] Verifique o dmesg com: dmesg | grep 'SSTF'\n");
	printf("=====================================================\n");

	return 0;
}

