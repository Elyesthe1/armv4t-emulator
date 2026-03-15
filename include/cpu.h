#ifndef CPU_H
#define CPU_H
#include "memory.h"
#include <stdbool.h>


#define MODE_USER       0x10
#define MODE_FIQ        0x11
#define MODE_IRQ        0x12
#define MODE_SUPERVISOR 0x13
#define MODE_ABORT      0x17
#define MODE_UNDEFINED  0x1B
#define MODE_SYSTEM     0x1F

#define FLAG_N (1 << 31)
#define FLAG_Z (1 << 30)
#define FLAG_C (1 << 29)
#define FLAG_V (1 << 28)

typedef struct s_cpu
{
    t_memory *memory;
    uint32_t registers[16];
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

void execute_data_processing(t_cpu *cpu, uint32_t instruction);
void execute_load_store(t_cpu *cpu, uint32_t instruction);
void execute_branch(t_cpu *cpu, uint32_t instruction);
void execute_coprocessor(t_cpu *cpu, uint32_t instruction);
void instruction_not_supported();

bool eval_condition(t_cpu *cpu, uint32_t instruction);

uint32_t get_N_bits(t_cpu *cpu);
uint32_t get_Z_bits(t_cpu *cpu);
uint32_t get_C_bits(t_cpu *cpu);
uint32_t get_V_bits(t_cpu *cpu);






#endif