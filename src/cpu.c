#include "../include/cpu.h"
#include <string.h>
#include <stdio.h>

void cpu_init(t_cpu *cpu, t_memory *mem)
{
    memset(cpu, 0, sizeof(t_cpu));
    cpu->memory = mem;
    cpu->CPSR = MODE_USER;
}

uint32_t cpu_fetch(t_cpu *cpu)
{
    uint32_t instruction = memory_read32(cpu->memory, cpu->Register[15]);
    cpu->Register[15] += 4;
    return instruction;
}

void cpu_dump(t_cpu *cpu)
{
    for(int i = 0; i < 16; i++)
        printf("R%-2d = 0x%08X\n", i, cpu->Register[i]);
    printf("CPSR = 0x%08X\n", cpu->CPSR);
}

void cpu_step(t_cpu *cpu)
{
    uint32_t instruction = cpu_fetch(cpu);
}


