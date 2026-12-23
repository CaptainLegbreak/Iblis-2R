// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_000000014180C188[];   // 0x000000014180C188

// 0x00000001414112B0
void* sub_00000001414112B0(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)g_000000014180C188, 42);
    return pOut;
}
