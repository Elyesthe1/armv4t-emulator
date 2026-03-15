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
    uint32_t instruction = memory_read32(cpu->memory, cpu->registers[15]);
    cpu->registers[15] += 4;
    return instruction;
}

void cpu_dump(t_cpu *cpu)
{
    for(int i = 0; i < 16; i++)
        printf("R%-2d = 0x%08X\n", i, cpu->registers[i]);
    printf("CPSR = 0x%08X\n", cpu->CPSR);
}

void instruction_not_supported()
{
    fprintf(stderr, "Error: unsupported instruction\n");
}

uint32_t get_N_bits(t_cpu *cpu)
{
    return (cpu->CPSR >> 31) & 1;
}
uint32_t get_Z_bits(t_cpu *cpu) 
{
    return (cpu->CPSR >> 30) & 1;
}
uint32_t get_C_bits(t_cpu *cpu)
{
    return (cpu->CPSR >> 29) & 1;  
}
uint32_t get_V_bits(t_cpu *cpu)
{
    return (cpu->CPSR >> 28) & 1;
}

bool eval_condition(t_cpu *cpu, const uint32_t conditions)
{
    switch (conditions)
    {
        case 0: if (get_Z_bits(cpu)) return true; break;
        case 1: if (!get_Z_bits(cpu)) return true; break;
        case 2: if (get_C_bits(cpu)) return true; break;
        case 3: if (!get_C_bits(cpu)) return true; break;
        case 4: if (get_N_bits(cpu)) return true; break;
        case 5: if (!get_N_bits(cpu)) return true; break;
        case 6: if (get_V_bits(cpu)) return true; break;
        case 7: if (!get_V_bits(cpu)) return true; break;
        case 8: if (get_C_bits(cpu) && !get_Z_bits(cpu)) return true; break;
        case 9: if (!get_C_bits(cpu) || get_Z_bits(cpu)) return true; break;
        case 10: if (get_N_bits(cpu) == get_V_bits(cpu)) return true; break;
        case 11: if (get_N_bits(cpu) != get_V_bits(cpu)) return true; break;
        case 12: if (!get_Z_bits(cpu) && get_N_bits(cpu) == get_V_bits(cpu)) return true; break;
        case 13: if (get_Z_bits(cpu) && get_N_bits(cpu) != get_V_bits(cpu)) return true; break;
        case 14: return true;
    }
    return false;
}

void update_flags_CV(t_cpu *cpu ,uint32_t result) {}


void update_flags(t_cpu *cpu, uint32_t result, int update_cv)
{
    if (result == 0)
        cpu->CPSR |= FLAG_Z;
    else
        cpu->CPSR &= ~FLAG_Z;
    if (result >> 31)
        cpu->CPSR |= FLAG_N;
    else
        cpu->CPSR &= ~FLAG_N;
    if (update_cv)
        update_flags_CV(cpu ,result);
}
void execute_MVN(t_cpu *cpu, uint32_t instruction) {}
void execute_BIC(t_cpu *cpu, uint32_t instruction){}
void execute_ORR(t_cpu *cpu, uint32_t instruction){}
void execute_CMN(t_cpu *cpu, uint32_t instruction){}
void execute_TEQ(t_cpu *cpu, uint32_t instruction){}
void execute_TST(t_cpu *cpu, uint32_t instruction){}
void execute_RSC(t_cpu *cpu, uint32_t instruction){}
void execute_SBC(t_cpu *cpu, uint32_t instruction){}
void execute_ADC(t_cpu *cpu, uint32_t instruction){}
void execute_RSB(t_cpu *cpu, uint32_t instruction){}
void execute_EOR(t_cpu *cpu, uint32_t instruction){}


void execute_MOV(t_cpu *cpu, uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF; // keep bits 12 to 15
    if ((instruction >> 25) & 1) // bits I, source in register or not
        cpu->registers[register_dest] = instruction & 0xFF;
    else
        cpu->registers[register_dest] = cpu->registers[instruction & 0xF]; // keep 0 - 3
    if ((instruction >> 20) & 1) // bits S update conditional flags
        update_flags(cpu, cpu->registers[register_dest], 0);
}

void execute_CMP(t_cpu *cpu, uint32_t instruction)
{
    if ((instruction >> 25) & 1) // bits I, source in register or not
        update_flags(cpu, cpu->registers[(instruction >> 16) & 0xF] - (instruction & 0xFF), 1);
    else
        update_flags(cpu, cpu->registers[(instruction >> 16) & 0xF] - cpu->registers[instruction & 0xF], 1);
}
void execute_ADD(t_cpu *cpu, uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF; // keep bits 12 to 15
    if ((instruction >> 25) & 1) // bits I, source in register or not
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] + (instruction & 0xFF);
    else
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] + cpu->registers[instruction & 0xF];
    if ((instruction >> 20) & 1) // bits S update conditional flags
        update_flags(cpu, cpu->registers[register_dest], 1);
}
void execute_SUB(t_cpu *cpu, uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF; // keep bits 12 to 15
    if ((instruction >> 25) & 1) // bits I, source in register or not
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] - (instruction & 0xFF);
    else
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] - cpu->registers[instruction & 0xF];
    if ((instruction >> 20) & 1) // bits S update conditional flags
        update_flags(cpu, cpu->registers[register_dest], 1);
}
void execute_AND(t_cpu *cpu, uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF; // keep bits 12 to 15
    if ((instruction >> 25) & 1) // bits I, source in register or not
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] & (instruction & 0xFF);
    else
        cpu->registers[register_dest] =  cpu->registers[(instruction >> 16) & 0xF] & cpu->registers[instruction & 0xF];
    if ((instruction >> 20) & 1) // bits S update conditional flags
        update_flags(cpu, cpu->registers[register_dest], 1);
}

void execute_data_processing(t_cpu *cpu, uint32_t instruction)
{
    if (!eval_condition(cpu, (instruction >> 28) & 0xF)) // keep last 4bits
        return;
    uint32_t opcode = (instruction >> 21) & 0xF; // keep bits 21 22
    switch (opcode)
    {
        case 0: execute_AND(cpu, instruction); break;
        case 1: execute_EOR(cpu, instruction); break;
        case 2: execute_SUB(cpu, instruction); break;
        case 3: execute_RSB(cpu, instruction); break;
        case 4: execute_ADD(cpu, instruction); break;
        case 5: execute_ADC(cpu, instruction); break;
        case 6: execute_SBC(cpu, instruction); break;
        case 7: execute_RSC(cpu, instruction); break;
        case 8: execute_TST(cpu, instruction); break;
        case 9: execute_TEQ(cpu, instruction); break;
        case 10: execute_CMP(cpu, instruction); break;
        case 11: execute_CMN(cpu, instruction); break;
        case 12: execute_ORR(cpu, instruction); break;
        case 13: execute_MOV(cpu, instruction); break;
        case 14: execute_BIC(cpu, instruction); break;
        case 15: execute_MVN(cpu, instruction); break;
        default: instruction_not_supported(); break;
    }
}

void execute_branch(t_cpu *cpu,  uint32_t instruction)
{
    if (!eval_condition(cpu, (instruction >> 28) & 0xF)) // keep last 4bits
        return;
    if ((instruction >> 24) & 1)
        cpu->registers[14] = cpu->registers[15];
    int32_t offset = instruction & 0xFFFFFF;
    if ((offset >> 23) & 1)
        offset |= 0xFF000000;
    cpu->registers[15] += (offset * 4);
}

void execute_store(t_cpu *cpu,  uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF ;
    uint32_t register_n = (instruction >> 16) & 0xF ;
    uint32_t offset = instruction  & 0xFFF ;
    if ((instruction >> 23) & 1 )
        memory_write32(cpu->memory, cpu->registers[register_n] + offset, cpu->registers[register_dest]);
    else
        memory_write32(cpu->memory, cpu->registers[register_n] - offset, cpu->registers[register_dest]);
}
void execute_load(t_cpu *cpu,  uint32_t instruction)
{
    uint32_t register_dest = (instruction >> 12) & 0xF ;
    uint32_t register_n = (instruction >> 16) & 0xF ;
    uint32_t offset = instruction  & 0xFFF ;
    if ((instruction >> 23) & 1 )
        cpu->registers[register_dest] = memory_read32(cpu->memory, cpu->registers[register_n] + offset);
    else
        cpu->registers[register_dest] = memory_read32(cpu->memory, cpu->registers[register_n] - offset);
}

void execute_load_store(t_cpu *cpu,  uint32_t instruction)
{
    if (!eval_condition(cpu, (instruction >> 28) & 0xF)) // keep last 4bits
        return;
    if ((instruction >> 20) & 1)
        execute_load(cpu, instruction);
    else
        execute_store(cpu, instruction);
}
void execute_coprocessor(t_cpu *cpu,  uint32_t instruction){}



void cpu_step(t_cpu *cpu)
{
    uint32_t instruction = cpu_fetch(cpu);
    uint32_t category = (instruction >> 26 ) & 0x3; // keep bits 26 27
    switch (category)
    {
        case 0: execute_data_processing(cpu, instruction); break;
        case 1: execute_load_store(cpu, instruction); break;
        case 2: execute_branch(cpu, instruction); break;
        case 3: execute_coprocessor(cpu, instruction); break;
        default: instruction_not_supported(); break;
    }
}


