# DAT format research
Verified: nothing. No DAT file has been examined.
Unknown: container, encryption, compression, preset table, sample encoding, key zones, velocity layers.
Evidence needed (originals stay read-only, never committed):
1. File names and byte sizes of all DAT files and the DLL.
2. First 4 KB of PS01 - Keyboards.dat: `xxd -l 4096 "PS01 - Keyboards.dat" > ps01_head.txt`
3. Preset names as shown by the original plugin, in order.
