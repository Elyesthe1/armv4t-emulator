#ifndef CPU_H
#define CPU_H
#include "memory.h"

#define MODE_USER       0x10
#define MODE_FIQ        0x11
#define MODE_IRQ        0x12
#define MODE_SUPERVISOR 0x13
#define MODE_ABORT      0x17
#define MODE_UNDEFINED  0x1B
#define MODE_SYSTEM     0x1F

typedef struct s_cpu
{
    t_memory *memory;
    uint32_t Register[16];
    uint32_t CPSR;

    uint32_t spsr_fiq;
    uint32_t spsr_irq;
    uint32_t spsr_svc;
    uint32_t spsr_abt;
    uint32_t spsr_und;


}t_cpu;

void cpu_init(t_cpu *cpu, t_memory *mem);
uint32_t cpu_fetch(t_cpu *cpu);
void cpu_step(t_cpu *cpu);
void cpu_dump(t_cpu *cpu);





#endif