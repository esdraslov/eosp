#ifndef DISCHELP_H
#define DISCHELP_H

#include <stdint.h>
#include "atapio.h"
#include "fs/vfs.h"

enum modes
{
    DMODE_ATA
};
int current_mode = DMODE_ATA;

const int sector_size = 512;

void read_disc(uint16_t *buffer, partitionid_t part, uint32_t offset, uint16_t count);

#endif
