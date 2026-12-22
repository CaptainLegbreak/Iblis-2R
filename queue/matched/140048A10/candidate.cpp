// Written by port/gen2.py from the disassembly.

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415C2760();   // 0x00000001415C2760
extern char g_0000000141E54F90[];   // 0x0000000141E54F90
extern const char g_000000014178B970[];   // 0x000000014178B970

// 0x0000000140048A10
void sub_0000000140048A10()
{
    sub_000000014005CDA0((String_140035890*)g_0000000141E54F90, (const char*)g_000000014178B970, 10);
    atexit(sub_00000001415C2760);
}
