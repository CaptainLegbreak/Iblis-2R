struct ErrorInfo_14143F950
{
    const char* szMessage;      // 0x00
    const char* pText;          // 0x08
    int nLine;                  // 0x10
};

struct Parser_14143F950
{
    unsigned short* pAddress;           // 0x00
    const char* szError;                // 0x08
    const char* pText;                  // 0x10
    int nState;                         // 0x18
    int nLength;                        // 0x1C
    int nLine;                          // 0x20
    int nComponent;                     // 0x24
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

// Reads the current token as a hexadecimal number.
static __forceinline int ReadHexToken(Parser_14143F950* pParser)
{
    int nLength = pParser->nTokenLength;
    int nStart = pParser->nTokenStart;
    const char* pText = pParser->pText;
    if (nStart + nLength > pParser->nLength)
    {
        Parser_Error_14143F950(pParser, 15, "Invalid token", pText);
        return 0;
    }

    const char* pChar = pText + nStart;
    const char* pEnd = pChar + nLength;
    int nValue = 0;
    for (; *pChar && pChar < pEnd; ++pChar)
    {
        int nDigit;
        switch (*pChar)
        {
        case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            nDigit = *pChar - '0';
            break;
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            nDigit = *pChar - 'a' + 10;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
            nDigit = *pChar - 'A' + 10;
            break;
        default:
            Parser_Error_14143F950(pParser, 1, "Non-hexidecimal token input", pText);
            return 0;
        }
        nValue = nValue << 4 | nDigit;
    }
    return nValue;
}

// Adds the current token to the address as a 16-bit component.
// 0x000000014143FA90
void sub_000000014143FA90(Parser_14143F950* pParser)
{
    int nValue = ReadHexToken(pParser);
    int nComponent = pParser->nComponent;
    if (nComponent >= 8)
    {
        Parser_Error_14143F950(pParser, 4, "Only 8 16bit components are allowed", pParser->pText);
        return;
    }
    if (nValue > 0xFFFF)
    {
        Parser_Error_14143F950(pParser, 6, "IPv6 address components must be <= 65535", pParser->pText);
        return;
    }
    pParser->nTokenStart = 0;
    pParser->nTokenLength = 0;
    pParser->pAddress[nComponent] = (unsigned short)nValue;
    pParser->nComponent = nComponent + 1;
}
