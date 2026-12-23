Family 4 seed 140324790 (844 bytes): reconstructed charset/locale table init from disassembly. Static guard at 0x141F8D8D8 (thread-local guard calls 14156e2cc/14156e12c/14156e26c) initializes a 6-entry 0x28-byte table (Latin, Cyrillic, Korean, CJK, Thai, Japanese with range strings) allocated via virtual allocator from 140bb4bd0, sized 0xf0 and filled with memcpy 1415714e0. Globals: pointer 0x141F8D9D8, count 0x141F8D9E0 = 6, capacity 0x141F8D9E8 = 6, result/global slot 0x141F8D868.

Then allocates 6 zeroed 16-byte shared_ptr-like pairs, loops over table entries calling 1403235e0(&tmp, entry), stores pair, releases old refcount with lock xadd on +8/+0xc and virtual slots +0x10/+0x18. Final calls 140326280(&result48,&result30), sets 0x141F8D868 to 0x141717548 then 0x141732038 around 140327030(0x141F8D870,&result48), and destroys result30/result48 with 1402a3a60.

Candidate compiles to 805 bytes / 164 instructions vs target 844 bytes. Remaining difference is exact source shape for the guarded static initializer/string setup and compiler codegen for the table/allocator sequence (the external helper bodies and static string data are not modeled).

