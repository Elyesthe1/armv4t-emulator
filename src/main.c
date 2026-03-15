#include "../include/cpu.h"

int main()
{
    t_memory mem;
    t_cpu cpu;

    memory_init(&mem);
    memory_load_binary(&mem, "test/test.bin");
    cpu_init(&cpu, &mem);

    for(int i = 0; i < 100; i++)
        cpu_step(&cpu);
    cpu_dump(&cpu);
}