// Profiler (D2R): fetches the profiler context (0x1412A5A20), runs 0x1412A65F0 and reports success.

struct ProfilerContext;

ProfilerContext* sub_00000001412A5A20();   // 0x00000001412A5A20
void sub_00000001412A65F0();   // 0x00000001412A65F0

// 0x000000014120D800
bool sub_000000014120D800()
{
    sub_00000001412A5A20();
    sub_00000001412A65F0();
    return true;
}
