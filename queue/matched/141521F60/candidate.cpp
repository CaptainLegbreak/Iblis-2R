// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001418212A0[];   // 0x00000001418212A0

// 0x0000000141521F60
void* sub_0000000141521F60(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_00000001418212A0, 60);
    return pOut;
}
