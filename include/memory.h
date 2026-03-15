#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>


#define MEMSIZE 0x10000 // 1MB

typedef struct s_memory 
{
    uint8_t mem[MEMSIZE];

} t_memory;

uint32_t memory_read32(t_memory *mem, uint32_t addr);
uint16_t memory_read16(t_memory *mem, uint32_t addr);
uint8_t memory_read8(t_memory *mem, uint32_t addr);

void memory_write32(t_memory *mem, uint32_t addr, uint32_t val);
void memory_write16(t_memory *mem, uint32_t addr, uint16_t val);
void memory_write8(t_memory *mem, uint32_t addr, uint8_t val);

void memory_init(t_memory *mem);
int memory_load_binary(t_memory *mem, const char *path);



#endif