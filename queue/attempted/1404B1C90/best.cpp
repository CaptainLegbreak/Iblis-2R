int sub_00000001409A2790(char* pBuffer, unsigned long long nSize, unsigned char nLevel, const char* szFormat, void* pArg5, void* pArg6, void* pArg7);   // 0x00000001409A2790
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// Formats a message into a 1 KB buffer and, at level 2, logs it to the Prism channel.
// 0x00000001404B1C90
void sub_00000001404B1C90(void* pContext, unsigned char nLevel, const char* szFormat, void* pArg4, void* pArg5)
{
    char aBuffer[0x400];
    sub_00000001409A2790(aBuffer, sizeof(aBuffer), nLevel, szFormat, pArg4, 0, pArg5);
    if (nLevel == 2)
        sub_0000000140B57020("Prism", 4, 0, 0, "<>", aBuffer);
}
