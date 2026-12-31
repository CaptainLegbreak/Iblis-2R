// Log function handed to the Prism library: formats the message and writes the errors to the game's log.

enum LogLevel_1404B1C90 : unsigned char
{
    LOG_DEBUG,
    LOG_INFO,
    LOG_ERROR
};

void sub_00000001409A2790(char* szDest, int nDest, unsigned char nLevel, const char* szFormat, void* pArgs, int nUnused, void* pContext);   // 0x00000001409A2790
// iblis: differs the second argument is the buffer's size and the fourth onward are the log call's own; the definition's unit left them untyped
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// 0x00000001404B1C90
void sub_00000001404B1C90(void* pUser, unsigned char nLevel, const char* szFormat, void* pArgs, void* pUnused, void* pContext)
{
    char szText[0x400];
    sub_00000001409A2790(szText, sizeof(szText), nLevel, szFormat, pArgs, 1, pContext);
    if (nLevel == LOG_ERROR)
        sub_0000000140B57020("Prism", 4, "<>", 0, szText);
}
