# Esdraslov's Operating System Project

A completely open-source project NOT based on Linux

## Current progress

* Partial implementation of the GDT:

^ Hardcoded GDT and no TSS
* Master Boot Record (MBR) support
* Partial implementation of FAT16, Ext2 and EOSFS

^ FAT16 and Ext2 implementations have an issue I am not able to fix. EOSFS still being designed

### TODO:

1. Fully implement at least one filesystem
2. Add a TSS and ring 3 permissions/restrictions to the GDT
3. Implement executables

I'll add more goals as the OS evolves

## Want to contribute?

If for any reason you want to contribute, make sure to follow this guideline:

1. NO AI: I'm no longer using AI here, and you shouldn't be using either. Using AI for documentation isn't excusable.
2. Test before pushing: Even if it's not working, testing ensures that anyone can know if the code needs any changes, just make sure to indicate if the code is working or not somewhere
3. Document your code: No one wants to stare at a file trying to understand what it does, so document it, and if possible, try to improve any unclear documentation.

