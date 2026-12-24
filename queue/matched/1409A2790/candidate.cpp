int sub_00000001400A5C90(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A5C90
int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
int sub_0000000140748930(char* szBuffer, const char* szFormat, ...);   // 0x0000000140748930

// "\n"
extern const char* const g_000000014158F6B8[5];   // 0x000000014158F6B8
// the result categories' names
extern const char* const g_000000014158F6E0[3];   // 0x000000014158F6E0
// the severities' names

// A result: its category in the low byte, its code in the high half.
union Result_1409A2790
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
// 0x00000001409A2790
void sub_00000001409A2790(void* pFirst, void* pSecond, unsigned char nSeverity, const char* szContext,
                          Result_1409A2790 tResult, int nUnused, const char* szMessage)
{ Result_1409A2790& l_tResult = tResult;
    char szResult[0x20];
    if (!nSeverity && !l_tResult.nCode)
        szResult[0] = 0;
    else
        sub_00000001400A5C90(szResult, " %s (0x%08x)", l_tResult.nCategory < 5 ? g_000000014158F6B8[l_tResult.nCategory] : "Unknown", l_tResult.nCode);
    char szContextText[0x80];
    if (szContext)
        sub_0000000140748930(szContextText, "%s: ", szContext);
    else
        szContextText[0] = 0;
    sub_00000001400D05A0(pFirst, pSecond, "prism: %s%s: %s%s%s", nSeverity < 3 ? g_000000014158F6E0[nSeverity] : "Unknown",
                         szResult, szContextText, szMessage, "\n");
}
