// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_000000014180C1E8[];   // 0x000000014180C1E8

// 0x0000000141411B30
void* sub_0000000141411B30(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)g_000000014180C1E8, 42);
    return pOut;
}
