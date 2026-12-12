// True when either of the two related states (9 or 31) is active.

bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0

// 0x00000001400A1F00
bool sub_00000001400A1F00()
{
    return sub_00000001400A03E0(9) || sub_00000001400A03E0(31);
}
