// Profiler (D2R): the member at +0x48 of the per-thread profiler block 0x1412A5A40 returns.

struct ProfilerContext
{
    char _unk0x00[0x08];
};

struct ProfilerThreadBlock_5A40
{
    char _unk0x00[0x48];
    ProfilerContext tField48;                    // +0x48
};

ProfilerThreadBlock_5A40* sub_00000001412A5A40();   // 0x00000001412A5A40

// 0x00000001412A5A20
ProfilerContext* sub_00000001412A5A20()
{
    return &sub_00000001412A5A40()->tField48;
}
