int sub_0000000140A153A0(char* pBuffer, unsigned long long nSize, unsigned char nLevel, const char* szFormat, void* pArg5, void* pArg6, void* pArg7);   // 0x0000000140A153A0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Formats a message into a 1 KB buffer and, at level 2, logs it to the Prism channel.
// 0x000000014051FFC0
void sub_000000014051FFC0(void* pContext, unsigned char nLevel, const char* szFormat, void* pArg4, void* pArg5)
{
    char aBuffer[0x400];
    sub_0000000140A153A0(aBuffer, sizeof(aBuffer), nLevel, szFormat, pArg4, 0, pArg5);
    if (nLevel == 2)
        sub_0000000140BD1C10("Prism", 4, 0, 0, "<>", aBuffer);
}
