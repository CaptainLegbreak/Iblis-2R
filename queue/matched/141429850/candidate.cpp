// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_0000000141810F88[];   // 0x0000000141810F88

// 0x0000000141429850
void* sub_0000000141429850(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_0000000141810F88, 43);
    return pOut;
}
