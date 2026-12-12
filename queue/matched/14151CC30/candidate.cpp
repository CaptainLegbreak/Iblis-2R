// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_0000000141820B70[];   // 0x0000000141820B70

// 0x000000014151CC30
void* sub_000000014151CC30(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_0000000141820B70, 44);
    return pOut;
}
