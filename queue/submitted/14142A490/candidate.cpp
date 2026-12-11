// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_0000000141811090[];   // 0x0000000141811090

// 0x000000014142A490
void* sub_000000014142A490(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_0000000141811090, 50);
    return pOut;
}
