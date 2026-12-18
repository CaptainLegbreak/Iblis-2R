// Profiler (D2R): the member at +0x10 of the per-thread profiler block 0x1412A5A40 returns.

struct ProfilerThreadBlock_5A40
{
    char _unk0x00[0x10];
    char tField10;                    // +0x10
};

ProfilerThreadBlock_5A40* sub_00000001412A5A40();   // 0x00000001412A5A40

// 0x00000001412A5CF0
void* sub_00000001412A5CF0()
{
    return &sub_00000001412A5A40()->tField10;
}
