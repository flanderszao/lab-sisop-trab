#include <inttypes.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

volatile int initialized_data = 30;
volatile int zero_initialized_data;

static void print_segments(void)
{
	volatile int stack_local = 1;

	printf("PID=%ld\n", (long)getpid());
	printf("DATA=%p\n", (void *)&initialized_data);
	printf("BSS=%p\n", (void *)&zero_initialized_data);
	printf("CODE=0x%" PRIxPTR "\n", (uintptr_t)print_segments);
	printf("STACK=%p\n", (void *)&stack_local);
	fflush(stdout);

	for (;;)
		pause();
}

int main(void)
{
	print_segments();
	return 0;
}
