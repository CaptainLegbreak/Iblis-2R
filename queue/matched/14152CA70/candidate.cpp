// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_0000000141821AE8[];   // 0x0000000141821AE8

// 0x000000014152CA70
void* sub_000000014152CA70(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_0000000141821AE8, 36);
    return pOut;
}
