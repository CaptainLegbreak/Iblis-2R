// Reads the current token as a decimal number; a token past the end of the text or a character that is not a
// digit is reported through the error callback and reads as 0.

struct ErrorInfo_14143F950
{
    const char* szMessage;      // 0x00
    const char* pText;          // 0x08
    int nLine;                  // 0x10
};

struct Parser_14143F950
{
    char aUnknown00[0x08];
    const char* szError;                // 0x08
    const char* pText;                  // 0x10
    int nState;                         // 0x18
    int nLength;                        // 0x1C
    int nLine;                          // 0x20
    char aUnknown24[0x28 - 0x24];
    int nTokenStart;                    // 0x28
    int nTokenLength;                   // 0x2C
    char aUnknown30[0x44 - 0x30];
    unsigned int nFlags;                // 0x44
    void (*pfnError)(int nCode, ErrorInfo_14143F950* pInfo, void* pUser);   // 0x48
    void* pUser;                        // 0x50
};

inline void Parser_Error_14143F950(Parser_14143F950* pParser, int nCode, const char* szMessage, const char* pText)
{
    ErrorInfo_14143F950 tInfo;
    tInfo.szMessage = szMessage;
    tInfo.pText = pText;
    tInfo.nLine = pParser->nLine;
    pParser->pfnError(nCode, &tInfo, pParser->pUser);
    pParser->nFlags |= 2;
    pParser->szError = szMessage;
    pParser->nState = 8;
}

// 0x000000014143F950
int sub_000000014143F950(Parser_14143F950* pParser)
{
    int nLength = pParser->nTokenLength;
    int nStart = pParser->nTokenStart;
    const char* pText = pParser->pText;
    if (nStart + nLength > pParser->nLength)
    {
        Parser_Error_14143F950(pParser, 14, "Invalid token", pText);
        return 0;
    }

    const char* pChar = pText + nStart;
    const char* pEnd = pChar + nLength;
    int nValue = 0;
    for (; *pChar && pChar < pEnd; ++pChar)
    {
        switch (*pChar)
        {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            nValue = nValue * 10 + *pChar - '0';
            break;
        default:
            Parser_Error_14143F950(pParser, 1, "Non-decimal in token input", pText);
            return 0;
        }
    }
    return nValue;
}
