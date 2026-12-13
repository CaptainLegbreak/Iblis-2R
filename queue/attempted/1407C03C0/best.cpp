typedef unsigned long long size_t;
extern "C" size_t strlen(const char* szText);
#pragma intrinsic(strlen)

extern int g_0000000141EF818C;   // 0x0000000141EF818C
extern volatile size_t g_0000000141F6FE60;   // 0x0000000141F6FE60
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
extern const char g_0000000141753ED0[];   // 0x0000000141753ED0
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...);   // 0x00000001407D03D0

// Logs a source location when logging is on: strips the build's source-root prefix from the file name (its length
// is measured once from an empty root in this build), then writes file, line and the message.
// 0x00000001407C03C0
int sub_00000001407C03C0(const char* szFile, int nLine, const char* szMessage)
{
    if (g_0000000141EF818C)
    {
        size_t nRootLength = g_0000000141F6FE60;
        if (!nRootLength)
        {
            nRootLength = strlen("");
            g_0000000141F6FE60 = nRootLength;
        }
        const char* szShort = strlen(szFile) > nRootLength ? szFile + nRootLength : szFile;
        sub_00000001407D03D0(g_00000001415F6C40, g_0000000141753ED0, szShort, nLine, szMessage);
        return 1;
    }
    return 0;
}
