// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415AFA90();   // 0x00000001415AFA90
extern char g_00000001419E7248[];   // 0x00000001419E7248
extern const char g_000000014171767C[];   // 0x000000014171767C

// 0x000000014002F7E0
void sub_000000014002F7E0()
{
    sub_000000014005CDA0((String_140035890*)g_00000001419E7248, (const char*)g_000000014171767C, 5);
    atexit(sub_00000001415AFA90);
}
