// Clears the 0x960-byte table 0x142A48F60 and the counters 0x142A498C0, 0x142A48F54 and 0x142A48F58. Written from
// the disassembly.

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern unsigned char g_0000000142A48F60[0x960];   // 0x0000000142A48F60
extern int g_0000000142A498C0;   // 0x0000000142A498C0
extern int g_0000000142A48F54;   // 0x0000000142A48F54
extern int g_0000000142A48F58;   // 0x0000000142A48F58

// 0x0000000140128C50
void sub_0000000140128C50()
{
    memset(g_0000000142A48F60, 0, sizeof(g_0000000142A48F60));
    g_0000000142A498C0 = 0;
    g_0000000142A48F54 = 0;
    g_0000000142A48F58 = 0;
}
