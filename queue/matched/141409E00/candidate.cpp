// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180B930[];   // 0x000000014180B930

// 0x0000000141409E00
void* sub_0000000141409E00(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180B930, 46);
    return pOut;
}
