// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180A368[];   // 0x000000014180A368

// 0x00000001413FAB50
void* sub_00000001413FAB50(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180A368, 46);
    return pOut;
}
