// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180B6D8[];   // 0x000000014180B6D8

// 0x000000014140D520
void* sub_000000014140D520(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180B6D8, 45);
    return pOut;
}
