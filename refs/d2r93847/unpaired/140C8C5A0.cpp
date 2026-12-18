// The table 0x1427E17C0 entry for indexes below 16, else 0x140C8C750's; stored in the result. Written from the disassembly as a
// plain function with an explicit result pointer.

extern const int g_00000001427E17C0[16];   // 0x00000001427E17C0
void sub_0000000140C8C750(int* pResult, unsigned int nIndex);   // 0x0000000140C8C750

// 0x0000000140C8C5A0
int* sub_0000000140C8C5A0(int* pResult, unsigned int nIndex)
{
    if (nIndex < 16)
        *pResult = g_00000001427E17C0[nIndex];
    else
        sub_0000000140C8C750(pResult, nIndex);
    return pResult;
}
