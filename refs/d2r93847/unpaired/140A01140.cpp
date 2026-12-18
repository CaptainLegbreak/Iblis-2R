// Copies the string into the 0x30C-byte global buffer 0x1427D11F0 (0x141227840, a bounded copy; tail call).

void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
extern char g_00000001427D11F0[0x30C];   // 0x00000001427D11F0

// 0x0000000140A01140
void sub_0000000140A01140(const char* szSource)
{
    sub_0000000141227840(g_00000001427D11F0, 0x30C, szSource);
}
