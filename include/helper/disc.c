#include "disc.h"

void read_disc(uint16_t *buffer, partitionid_t part, uint32_t offset, uint16_t count)
{
    switch (current_mode) {
        default:
        case DMODE_ATA: {
            unsigned int lba = offset / sector_size;
            unsigned int sectors_to_read = ((offset + count) / sectors_to_read) - lba + 1;
            unsigned int first_offset = offset - lba * sectors_to_read;

            uint16_t temp_buffer[512];
            for (int i = 0;i < sectors_to_read;i++)
            {
                // TODO
            }

            break;
        }
    }
}
