// Copies the string into the global 1 KB buffer 0x1435764C0 (0x141259520, bounded copy); when it did not fit, the
// buffer is cleared. Written from the disassembly.

extern char g_00000001435764C0[0x400];   // 0x00000001435764C0
unsigned long long sub_0000000141259520(char* szDest, const char* szSource, unsigned long long nSize);   // 0x0000000141259520

// 0x0000000141255AD0
void sub_0000000141255AD0(const char* szSource)
{
    if (sub_0000000141259520(g_00000001435764C0, szSource, 0x400) >= 0x400)
    {
        g_00000001435764C0[0] = 0;
    }
}
