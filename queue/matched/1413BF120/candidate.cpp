// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001418056C0[];   // 0x00000001418056C0

// 0x00000001413BF120
void* sub_00000001413BF120(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_00000001418056C0, 60);
    return pOut;
}
