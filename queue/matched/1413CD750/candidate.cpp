// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_0000000141805FF8[];   // 0x0000000141805FF8

// 0x00000001413CD750
void* sub_00000001413CD750(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_0000000141805FF8, 54);
    return pOut;
}
