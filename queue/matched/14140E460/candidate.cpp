// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180B770[];   // 0x000000014180B770

// 0x000000014140E460
void* sub_000000014140E460(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180B770, 48);
    return pOut;
}
