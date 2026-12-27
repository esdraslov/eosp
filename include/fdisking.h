#ifndef FDISK_H
#define FDISK_H

#include "atapio.h"
#include "fs/ext2.h"
#include "fs/fat16.h"
#include "fs/eosfs.h"
#include "math.h"
#include "stdlib.h"
#include "fs/vfs.h"
#include "disk_structs.h"

struct partition_info {
    uint8_t drive_id;
    uint32_t partition_index;
    uint32_t lba_start;         // Cached from MBR
};

enum filesystem {
    fat16,
    ext2,
    eosfs
};

void init_mbr(uint8_t drive_id);

void create_partition_mbr(uint8_t drive_id, uint8_t slot, uint32_t start_lba, uint32_t sector_count);

int detect_architect(uint8_t drive_id);

void format_partition_mbr(uint8_t drive_id, uint8_t slot, enum filesystem fs);

void list_root_dir(partitionid_t part, struct file *fbuffer, enum filesystem fs);

bool create_file_root(partitionid_t part, char *fname, enum filesystem fs);

#endif
