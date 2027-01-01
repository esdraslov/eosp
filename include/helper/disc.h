#ifndef diskHELP_H
#define diskHELP_H

#include <stdint.h>
#include "atapio.h"
#include "fs/vfs.h"
#include "strings.h"
#include "disk_structs.h"

enum modes
{
    DMODE_ATA
};
extern int current_rwmode; // should be set on boot by kernel.c

extern int DH_sector_size;

void read_disk(uint8_t *buffer, partitionid_t part, uint32_t offset, uint16_t count);
void write_disk(uint8_t buffer, partitionid_t part, uint32_t offset, uint16_t count);
inline void set_rwmode(enum modes mode)
{
    current_rwmode = mode;
}

#endif
