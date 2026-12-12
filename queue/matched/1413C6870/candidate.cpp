// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001418061A0[];   // 0x00000001418061A0

// 0x00000001413C6870
void* sub_00000001413C6870(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_00000001418061A0, 48);
    return pOut;
}
