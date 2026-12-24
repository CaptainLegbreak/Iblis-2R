Family 4 seed 1402DB2A0 (844 bytes): reconstructed charset/locale table init from disassembly. Static guard at 0x141E9E4C8 (thread-local guard calls 1414dfc8c/1414dfaec/1414dfc2c) initializes a 6-entry 0x28-byte table (Latin, Cyrillic, Korean, CJK, Thai, Japanese with range strings) allocated via virtual allocator from 140b3ac60, sized 0xf0 and filled with memcpy 1414e2ea0. Globals: pointer 0x141E9E5C8, count 0x141E9E5D0 = 6, capacity 0x141E9E5D8 = 6, result/global slot 0x141E9E458.

Then allocates 6 zeroed 16-byte shared_ptr-like pairs, loops over table entries calling 1402da0f0(&tmp, entry), stores pair, releases old refcount with lock xadd on +8/+0xc and virtual slots +0x10/+0x18. Final calls 1402DCD90(&result48,&result30), sets 0x141E9E458 to 0x14162B7F8 then 0x1416459D0 around 1402DDB40(0x141E9E460,&result48), and destroys result30/result48 with 14025bd10.

Candidate compiles to 805 bytes / 164 instructions vs target 844 bytes. Remaining difference is exact source shape for the guarded static initializer/string setup and compiler codegen for the table/allocator sequence (the external helper bodies and static string data are not modeled).

