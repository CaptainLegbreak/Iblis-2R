struct ErrorInfo_1413B0AC0
{
    const char* szMessage;      // 0x00
    const char* pText;          // 0x08
    int nLine;                  // 0x10
};

struct Parser_1413B0AC0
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
    void (*pfnError)(int nCode, ErrorInfo_1413B0AC0* pInfo, void* pUser);   // 0x48
    void* pUser;                        // 0x50
};

int sub_00000001413B0AC0(Parser_1413B0AC0* pParser);   // 0x00000001413B0AC0
void sub_00000001413B0C00(Parser_1413B0AC0* pParser);   // 0x00000001413B0C00

inline void Parser_Error_1413B0AC0(Parser_1413B0AC0* pParser, int nCode, const char* szMessage, const char* pText)
{
    ErrorInfo_1413B0AC0 tInfo;
    tInfo.szMessage = szMessage;
    tInfo.pText = pText;
    tInfo.nLine = pParser->nLine;
    pParser->pfnError(nCode, &tInfo, pParser->pUser);
    pParser->nFlags |= 2;
    pParser->szError = szMessage;
    pParser->nState = 8;
}

// Adds the current token to the address: one byte of an embedded IPv4 part, otherwise a 16-bit component.
// 0x00000001413B0DB0
void sub_00000001413B0DB0(Parser_1413B0AC0* pParser)
{
    if (pParser->nFlags & 4)
    {
        int nValue = sub_00000001413B0AC0(pParser);
        int nBytes = pParser->nBytes;
        if (nBytes >= 4)
        {
            Parser_Error_1413B0AC0(pParser, 5, "Only 4 8bit components are allowed in an IPv4 embedding", pParser->pText);
            return;
        }
        if (nValue > 255)
        {
            Parser_Error_1413B0AC0(pParser, 7, "IPv4 address components must be <= 255", pParser->pText);
            return;
        }
        if (pParser->nComponents > 6)
        {
            Parser_Error_1413B0AC0(pParser, 10, "IPv4 embedding must have at least 32bits", pParser->pText);
            return;
        }
        pParser->pAddress[pParser->nComponents + nBytes / 2] |= (unsigned short)(nValue << (8 - (nBytes & 1) * 8));
        pParser->nBytes = nBytes + 1;
        pParser->nTokenStart = 0;
        pParser->nTokenLength = 0;
        return;
    }
    sub_00000001413B0C00(pParser);
}
