// Profiler (D2R): the member at +0x1B8 of the per-thread profiler block 0x1412A5A40 returns.

struct ProfilerThreadBlock_5A40
{
    char _unk0x00[0x1B8];
    char tField1B8;                    // +0x1B8
};

ProfilerThreadBlock_5A40* sub_00000001412A5A40();   // 0x00000001412A5A40

// 0x00000001412A5D10
void* sub_00000001412A5D10()
{
    return &sub_00000001412A5A40()->tField1B8;
}
