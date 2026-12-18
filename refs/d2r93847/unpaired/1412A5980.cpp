// Profiler (D2R): the member at +0x18 of the per-thread profiler block 0x1412A5C00 returns.

struct ProfilerThreadBlock_5C00
{
    char _unk0x00[0x18];
    char tField18;                    // +0x18
};

ProfilerThreadBlock_5C00* sub_00000001412A5C00();   // 0x00000001412A5C00

// 0x00000001412A5980
void* sub_00000001412A5980()
{
    return &sub_00000001412A5C00()->tField18;
}
