// Profiler (D2R): the member at +0x20 of the per-thread profiler block 0x1412A5C00 returns.

struct ProfilerThreadBlock_5C00
{
    char _unk0x00[0x20];
    char tField20;                    // +0x20
};

ProfilerThreadBlock_5C00* sub_00000001412A5C00();   // 0x00000001412A5C00

// 0x00000001412A5A00
void* sub_00000001412A5A00()
{
    return &sub_00000001412A5C00()->tField20;
}
