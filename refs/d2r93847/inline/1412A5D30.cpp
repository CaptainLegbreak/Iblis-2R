// Profiler (D2R): the pointer at +0x10 of the per-thread profiler block 0x1412A5C00 returns.

struct ProfilerBuffer;

struct ProfilerThreadBlock_5C00
{
    char _unk0x00[0x10];
    ProfilerBuffer* pField10;                    // +0x10
};

ProfilerThreadBlock_5C00* sub_00000001412A5C00();   // 0x00000001412A5C00

// 0x00000001412A5D30
ProfilerBuffer* sub_00000001412A5D30()
{
    return sub_00000001412A5C00()->pField10;
}
