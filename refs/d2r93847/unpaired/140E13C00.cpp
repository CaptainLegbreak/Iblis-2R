// Sets the nine slots through 0x140F8AE90: slot i is on when i is below the count. Written from the disassembly.

void sub_0000000140F8AE90(int nSlot, bool bEnabled);   // 0x0000000140F8AE90

// 0x0000000140E13C00
void sub_0000000140E13C00(void* pUnused, int nCount)
{
    for (int i = 0; i < 9; ++i)
    {
        sub_0000000140F8AE90(i, i < nCount);
    }
}
