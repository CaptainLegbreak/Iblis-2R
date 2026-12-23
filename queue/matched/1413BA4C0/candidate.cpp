// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_0000000141804F50[];   // 0x0000000141804F50

// 0x00000001413BA4C0
void* sub_00000001413BA4C0(void* pThis, void* pOut)
{
    sub_000000014005CDA0((String_140035890*)pOut, (const char*)g_0000000141804F50, 45);
    return pOut;
}
