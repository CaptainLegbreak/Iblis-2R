unsigned long long sub_00000001401F33B0(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x00000001401F33B0

// 0x0000000140750030
void sub_0000000140750030(char* szBuffer)
{
    sub_00000001401F33B0(szBuffer, "/Minidump.dmp", 0x800);
}
