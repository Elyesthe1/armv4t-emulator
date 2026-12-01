#include "../include/cpu.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    t_memory mem;
    t_cpu cpu;
    const char *path = argc > 1 ? argv[1] : "test/test.bin";
    int steps = argc > 2 ? atoi(argv[2]) : 100;

    memory_init(&mem);
    if (memory_load_binary(&mem, path) == -1)
    {
        fprintf(stderr, "Error: cannot load binary '%s'\n", path);
        return 1;
    }
    cpu_init(&cpu, &mem);

    for(int i = 0; i < steps; i++)
        cpu_step(&cpu);
    cpu_dump(&cpu);
    return 0;
}
