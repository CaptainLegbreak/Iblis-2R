
## 2r-cl07 (claude), 2026-12-22 13:14:48Z

# 0x140C2DAD0

Result: DIFF (354 vs 361), register assignment only. Config reader callback: when the status is 0, for every section of the parsed document (array at +0x38) copy its name into a local game string (0x14005CDA0), and for every option of the section (array at +0x40) whose name compares equal to this reader's option name (+0x10, memcmp over the shorter length, then the length difference as int) assign the option's value (0x140069E00) to store->map[section name] (0x140095090, map at store+0x20); free the local string unless its capacity's top bit says it is the inline buffer.
Range-based for loops are needed (end computed once). Remaining difference: the original keeps this in the pushed r12 and saves rbp/rsi in home slots (frame 0x70); ours pushes r14 for this and saves six registers in the frame (0x80).
Tried: min operand order.
