int sub_00000001400BCC00(char* szBuffer, const char* szFormat, ...);   // 0x00000001400BCC00
int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0
int sub_00000001407B85E0(char* szBuffer, const char* szFormat, ...);   // 0x00000001407B85E0

extern const char g_0000000141718A84[];   // 0x0000000141718A84
// "\n"
extern const char* const g_00000001416714C8[5];   // 0x00000001416714C8
// the result categories' names
extern const char* const g_0000000141671468[3];   // 0x0000000141671468
// the severities' names

// A result: its category in the low byte, its code in the high half.
union Result_140A153A0
{
    unsigned long long nValue;
    struct
    {
        unsigned char nCategory;        // 0x00
        char pad01[3];
        unsigned int nCode;             // 0x04
    };
};

// Formats a "prism:" log line: severity, " category (code)" when there is one, the optional context, the message and
// a newline.
// 0x0000000140A153A0
void sub_0000000140A153A0(void* pFirst, void* pSecond, unsigned char nSeverity, const char* szContext,
                          Result_140A153A0 tResult, int nUnused, const char* szMessage)
{ Result_140A153A0& l_tResult = tResult;
    char szResult[0x20];
    if (!nSeverity && !l_tResult.nCode)
        szResult[0] = 0;
    else
        sub_00000001400BCC00(szResult, " %s (0x%08x)", l_tResult.nCategory < 5 ? g_00000001416714C8[l_tResult.nCategory] : "Unknown", l_tResult.nCode);
    char szContextText[0x80];
    if (szContext)
        sub_00000001407B85E0(szContextText, "%s: ", szContext);
    else
        szContextText[0] = 0;
    sub_00000001400E7CB0(pFirst, pSecond, "prism: %s%s: %s%s%s", nSeverity < 3 ? g_0000000141671468[nSeverity] : "Unknown",
                         szResult, szContextText, szMessage, g_0000000141718A84);
}
