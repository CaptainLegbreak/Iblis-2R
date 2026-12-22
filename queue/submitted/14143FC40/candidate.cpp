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
    char aUnknown24[0x28 - 0x24];
    int nTokenStart;                    // 0x28
    int nTokenLength;                   // 0x2C
    char aUnknown30[0x3C - 0x30];
    int nComponents;                    // 0x3C
    int nBytes;                         // 0x40
    unsigned int nFlags;                // 0x44
    void (*pfnError)(int nCode, ErrorInfo_14143F950* pInfo, void* pUser);   // 0x48
    void* pUser;                        // 0x50
};

int sub_000000014143F950(Parser_14143F950* pParser);   // 0x000000014143F950
void sub_000000014143FA90(Parser_14143F950* pParser);   // 0x000000014143FA90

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

// Adds the current token to the address: one byte of an embedded IPv4 part, otherwise a 16-bit component.
// 0x000000014143FC40
void sub_000000014143FC40(Parser_14143F950* pParser)
{
    if (pParser->nFlags & 4)
    {
        int nValue = sub_000000014143F950(pParser);
        int nBytes = pParser->nBytes;
        if (nBytes >= 4)
        {
            Parser_Error_14143F950(pParser, 5, "Only 4 8bit components are allowed in an IPv4 embedding", pParser->pText);
            return;
        }
        if (nValue > 255)
        {
            Parser_Error_14143F950(pParser, 7, "IPv4 address components must be <= 255", pParser->pText);
            return;
        }
        if (pParser->nComponents > 6)
        {
            Parser_Error_14143F950(pParser, 10, "IPv4 embedding must have at least 32bits", pParser->pText);
            return;
        }
        pParser->pAddress[pParser->nComponents + nBytes / 2] |= (unsigned short)(nValue << (8 - (nBytes & 1) * 8));
        pParser->nBytes = nBytes + 1;
        pParser->nTokenStart = 0;
        pParser->nTokenLength = 0;
        return;
    }
    sub_000000014143FA90(pParser);
}
