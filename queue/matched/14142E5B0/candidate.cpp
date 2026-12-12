// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001418113F0[];   // 0x00000001418113F0

// 0x000000014142E5B0
void* sub_000000014142E5B0(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_00000001418113F0, 53);
    return pOut;
}
