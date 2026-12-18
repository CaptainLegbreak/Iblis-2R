// Command-line option handler: sets the flag at 0x142A447C0 from the option's numeric value; always 1.

int sub_00000001412DA3A4(const char* szString);   // 0x00000001412DA3A4
extern bool g_0000000142A447C0;   // 0x0000000142A447C0

// 0x000000014040A9C0
int sub_000000014040A9C0(void* pArg1, void* pArg2, const char* szValue)
{
    g_0000000142A447C0 = sub_00000001412DA3A4(szValue) != 0;
    return 1;
}
