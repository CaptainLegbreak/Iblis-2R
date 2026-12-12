// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_00000001417B0344[];   // 0x00000001417B0344

// 0x00000001414F7F30
void* sub_00000001414F7F30(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_00000001417B0344, 3);
    return pOut;
}
