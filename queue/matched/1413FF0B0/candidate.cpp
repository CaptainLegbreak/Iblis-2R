// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180ABE8[];   // 0x000000014180ABE8

// 0x00000001413FF0B0
void* sub_00000001413FF0B0(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180ABE8, 54);
    return pOut;
}
