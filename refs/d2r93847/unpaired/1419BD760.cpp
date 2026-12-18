// True when no owner thread is recorded in 0x143BFA340 or it is the current one (0x14122B140). Written from the
// disassembly.

unsigned long long sub_000000014122B140();   // 0x000000014122B140
extern volatile unsigned long long g_0000000143BFA340;   // 0x0000000143BFA340

// 0x00000001419BD760
bool sub_00000001419BD760()
{
    return !g_0000000143BFA340 || g_0000000143BFA340 == sub_000000014122B140();
}
