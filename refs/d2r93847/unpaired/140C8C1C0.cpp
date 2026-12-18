// The table 0x1427E1800 entry for indexes below 16, else 0x140C8C7C0's; stored in the result. Written from the disassembly as a
// plain function with an explicit result pointer.

extern const int g_00000001427E1800[16];   // 0x00000001427E1800
void sub_0000000140C8C7C0(int* pResult, unsigned int nIndex);   // 0x0000000140C8C7C0

// 0x0000000140C8C1C0
int* sub_0000000140C8C1C0(int* pResult, unsigned int nIndex)
{
    if (nIndex < 16)
        *pResult = g_00000001427E1800[nIndex];
    else
        sub_0000000140C8C7C0(pResult, nIndex);
    return pResult;
}
