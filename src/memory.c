#include "../include/memory.h"

#include <string.h>
#include <fcntl.h>
#include <unistd.h>

void memory_init(t_memory *mem)
{
    memset(mem->mem, 0, MEMSIZE);
}

int memory_load_binary(t_memory *mem, const char *path)
{
    int fd = open(path, O_RDONLY);

    if (fd == -1)
        return -1;
    if (read(fd, mem->mem, MEMSIZE) == -1)
    {
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

uint8_t memory_read8(t_memory *mem, uint32_t addr)
{
    return mem->mem[addr];
}

uint16_t memory_read16(t_memory *mem, uint32_t addr)
{
    return (mem->mem[addr + 1] << 8) | mem->mem[addr];
}

uint32_t memory_read32(t_memory *mem, uint32_t addr)
{
    return (mem->mem[addr + 3] << 24) | (mem->mem[addr + 2] << 16) | (mem->mem[addr + 1] << 8) | mem->mem[addr];
}

void memory_write8(t_memory *mem, uint32_t addr, uint8_t val)
{
    mem->mem[addr] = val;
}

void memory_write16(t_memory *mem, uint32_t addr, uint16_t val)
{
    mem->mem[addr] = val & 0xFF;
    mem->mem[addr + 1] = val >> 8;

}

void memory_write32(t_memory *mem, uint32_t addr, uint32_t val)
{
    mem->mem[addr] = val & 0xFF;
    mem->mem[addr + 1] = val >> 8 & 0xFF;
    mem->mem[addr + 2] = val >> 16 & 0xFF;
    mem->mem[addr + 3] = val >> 24 & 0xFF;
}


