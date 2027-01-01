#include "disc.h"
#include "disk.h"
#include <stdint.h>

int DH_sector_size = 512;
int current_rwmode;

void read_disk(uint8_t *buffer, partitionid_t part, uint32_t offset, uint16_t count)
{
    switch (current_rwmode) {
        default:
        case DMODE_ATA: {

            uint16_t mbr[256];
            ata_read_sector(part.drive_id, 0, mbr);

            uint32_t buff_ind = 223 + (part.partition * 8);
            struct MBRPartition *mbrpart = (struct MBRPartition *)&mbr[buff_ind];

            uint32_t start_lba = mbrpart->lba_start;

            unsigned int off_lba = offset / DH_sector_size;
            unsigned int sectors_to_read = ((offset + count) / DH_sector_size) - off_lba + 1;
            unsigned int first_offset = offset - off_lba * sectors_to_read;
            unsigned int stop_byte = count - sectors_to_read*DH_sector_size;

            uint8_t temp_buffer[512];
            uint32_t lba = start_lba + off_lba;
            uint32_t dskip = 0;
            uint32_t sskip = first_offset;
            for (int i = 0;i < sectors_to_read;i++)
            {
                ata_read_sector(part.drive_id, lba+i, (uint16_t *)temp_buffer);
                if (i == 0)
                {
                    memskpcpy(buffer, temp_buffer, dskip, sskip, DH_sector_size - sskip);
                    dskip += DH_sector_size - sskip;
                    sskip = 0;
                } else if (i == sectors_to_read - 1)
                {
                    memskpcpy(buffer, temp_buffer, dskip, sskip, DH_sector_size - stop_byte);
                } else {
                    memskpcpy(buffer, temp_buffer, dskip, sskip, DH_sector_size);
                    dskip += DH_sector_size;
                }
            }

            break;
        }
    }
}

void write_disk(uint8_t *buffer, partitionid_t part, uint32_t offset, uint16_t count)
{
    switch (current_rwmode)
    {
        default:
        case DMODE_ATA: {
            uint16_t mbr[256];
            ata_read_sector(part.drive_id, 0, mbr);

            uint32_t buff_ind = 223 + (part.partition * 8);
            struct MBRPartition *mbrpart = (struct MBRPartition *)&mbr[buff_ind];

            uint32_t start_lba = mbrpart->lba_start;

            uint32_t off_lba = offset / DH_sector_size;
            unsigned int first_skip = offset - (offset / DH_sector_size * 512);
            unsigned int end_stop = count - (count / DH_sector_size * 512);
            unsigned int sectors_to_read = ((offset + count) / DH_sector_size) - off_lba + 1;

            uint8_t temp_buffer[512];
            uint32_t lba = start_lba + off_lba;
            uint32_t sskip = 0;
            uint32_t dskip = first_skip;
            for (int i = 0;i < sectors_to_read;i++)
            {
                ata_read_sector(part.drive_id, lba+i, (uint32_t *)temp_buffer);
                if (i == 0)
                {
                    memskpcpy(temp_buffer, buffer, dskip, sskip, DH_sector_size - dskip);
                    dskip = 0;
                    sskip += DH_sector_size - dskip;
                } else if (i == sectors_to_read-1)
                {
                    memskpcpy(temp_buffer, buffer, dskip, sskip, DH_sector_size - end_stop);
                } else {
                    memskpcpy(temp_buffer, buffer, dskip, sskip, DH_sector_size);
                    sskip += DH_sector_size;
                }
                ata_write_sector(part.drive_id, lba+i, (uint16_t *)temp_buffer);
            }
        }
    }
}
