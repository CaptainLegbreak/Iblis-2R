// Ported from D2R 93847 0x00000001412A5A00 by tools/port93847.py (pair: compiled, exact). The 93847 comments below are kept.
// Profiler (D2R): the member at +0x20 of the per-thread profiler block 0x1412A5C00 returns.

struct ProfilerThreadBlock_5C00
{
    char _unk0x00[0x20];
    char tField20;                    // +0x20
};

ProfilerThreadBlock_5C00* sub_0000000141571D88();   // 0x0000000141571D88

// 0x00000001415710A8
void* sub_00000001415710A8()
{
    return &sub_0000000141571D88()->tField20;
}
