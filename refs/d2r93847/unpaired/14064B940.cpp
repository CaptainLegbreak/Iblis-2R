// True when 0x1400CC1E0 says so, or when 0x140847140 does and 0x1406785D0 does not. Written from the disassembly.

bool sub_00000001400CC1E0();   // 0x00000001400CC1E0
bool sub_0000000140847140();   // 0x0000000140847140
bool sub_00000001406785D0();   // 0x00000001406785D0

// 0x000000014064B940
bool sub_000000014064B940()
{
    if (sub_00000001400CC1E0())
    {
        return true;
    }

    if (sub_0000000140847140() && !sub_00000001406785D0())
    {
        return true;
    }

    return false;
}
