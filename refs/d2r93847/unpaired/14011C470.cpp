// When 0x14008D3E0 allows it and flag 9 (0x1400CE500) is clear, sets 0x1F to false through 0x1400CDE00. Written
// from the disassembly.

bool sub_000000014008D3E0();   // 0x000000014008D3E0
unsigned char sub_00000001400CE500(int nIndex);   // 0x00000001400CE500
void sub_00000001400CDE00(int nId, bool bValue);   // 0x00000001400CDE00

// 0x000000014011C470
void sub_000000014011C470()
{
    if (sub_000000014008D3E0() && !sub_00000001400CE500(9))
    {
        sub_00000001400CDE00(0x1F, false);
    }
}
