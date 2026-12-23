// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AF860();   // 0x00000001415AF860
extern char g_00000001419E6760[];   // 0x00000001419E6760
extern const char g_0000000141717684[];   // 0x0000000141717684

// 0x000000014002F6C0
void sub_000000014002F6C0()
{
    sub_000000014005CDA0((String_140035890*)g_00000001419E6760, (const char*)g_0000000141717684, 5);
    atexit(sub_00000001415AF860);
}
