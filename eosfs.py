"""
Tool to manage with EOSFS partitions

not working, not sure why and too lazy to fix
"""

import struct
import argparse

parser = argparse.ArgumentParser(
    prog="EOSFS",
    description="Manage EOSFS partitions"
)
parser.add_argument("action", choices=["listr", "readr", "creater", "writer"])
parser.add_argument("image")
parser.add_argument("partition_slot", type=int)
parser.add_argument("--arg", "-a", required=False)

args = parser.parse_args()

SECTOR_LEN = 512
MAX_FILENAME = 64
FLAG_DIR = 1

sb_fmt = "<8s H I I 494x"
gd_fmt = "<B I 77x ?"
dir_fmt = f"<B {MAX_FILENAME}s I I I I ? ?"
cbh_fmt = "<I I 73x ?"

# We ignore CHS
MBRPartition_fmt = "<B 3x B 3x I I" 

f = open(args.image, "rb+")

def get_partition_start(img: IO, slot) -> int:
    mbr = img.read(512)
    index = 223 + (slot * 8)
    part = mbr[index:index+16]
    a = struct.unpack(MBRPartition_fmt, part)
    return a[3]

class dir_entry:
    def __init__(self, *arg):
        if isinstance(arg[0], bytes):
            byte = arg[0]

            stct = struct.unpack(dir_fmt, byte)
            self.name = stct[1]
            self.is_dir = (stct[0] & FLAG_DIR) == 1
            self.first_content_block = struct.pack("<I I", stct[3], stct[4])[0]
        elif isinstance(arg[0], str):
            name = arg[0]

            self.name = name

if args.action == "listr":
    part = get_partition_start(f, args.partition_slot)
    f.seek(part * SECTOR_LEN + (SECTOR_LEN * 3))
    item: dir_entry = dir_entry("a")
    while item.name != bytes(MAX_FILENAME):
        fil = f.read(83)
        item = dir_entry(fil)
        print(f"[{'D' if item.is_dir else 'F'}] {item.name}")
