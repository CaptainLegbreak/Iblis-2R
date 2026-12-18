// True unless the platform reports ready (0x1409EDDB0) and 0x140077DA0 says no.

int sub_00000001409EDDB0();   // 0x00000001409EDDB0
bool sub_0000000140077DA0();   // 0x0000000140077DA0

// 0x00000001400A0890
bool sub_00000001400A0890()
{
    return !sub_00000001409EDDB0() || sub_0000000140077DA0();
}
