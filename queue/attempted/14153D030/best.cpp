extern unsigned char g_000000014198B134;   // 0x000000014198B134
extern char g_00000001415E4A80;             // 0x00000001415E4A80

int sub_0000000140ABA270(const char* szFormat, ...);   // 0x0000000140ABA270

// 0x000000014153D030
void sub_000000014153D030(void* a1, void* a2, void* a3, int n4, void* a5)
{
    g_000000014198B134 = 0;
    sub_0000000140ABA270(&g_00000001415E4A80, a3, n4, a2, a1);
}
