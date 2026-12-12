// Written by port/gen2.py from the disassembly.

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014180C508[];   // 0x000000014180C508

// 0x00000001414146C0
void* sub_00000001414146C0(void* pThis, void* pOut)
{
    sub_000000014005CDA0(pOut, g_000000014180C508, 42);
    return pOut;
}
