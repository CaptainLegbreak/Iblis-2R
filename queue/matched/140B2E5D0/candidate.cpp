extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Buffer;
struct Text_1400E4020;
void sub_00000001400E4020(Text_1400E4020* pText, unsigned int nSize);   // 0x00000001400E4020

// A text buffer: 0x1400E4020 sizes it.
struct Text_140B2E5D0
{
    void* p00;                              // 0x00
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
};

// Reads line-based text: "##" lines are directives, "#" lines comments, any other line goes to the handler for the
// current mode.
struct Reader_140B2E5D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Finish();                  // 0x20
    char pad08[0x20 - 0x08];
    int nMode;                              // 0x20
    char pad24[0x40 - 0x24];
    Text_140B2E5D0 tText;                   // 0x40
    unsigned int nLines;                    // 0x58

    bool Directive(const char* pLine, unsigned int nLength);   // 0x0000000140B2E6F0
    bool ReadLine(const char* pLine, unsigned int nLength);    // 0x0000000140B2E870
    bool ReadLineAlt(const char* pLine, unsigned int nLength); // 0x0000000140B2ED90
    bool Read(const char* pSource, unsigned int nLength);
};

inline bool IsSpace_140B2E5D0(char c)
{
    return c == ' ' || (unsigned char)(c - 9) <= 4;
}

// Copies the text in and reads it line by line; a line whose handler fails stops the read.
// 0x0000000140B2E5D0
bool Reader_140B2E5D0::Read(const char* pSource, unsigned int nLength)
{
    sub_00000001400E4020((Text_1400E4020*)((Buffer*)&tText), nLength + 1);
    memcpy(tText.pData, pSource, nLength);
    tText.pData[nLength] = 0;
    char* pLine = tText.pData;
    char* p = tText.pData;
    char* pEnd = tText.pData + tText.nSize;
    while (p < pEnd)
    {
        if (*p != '\n' && *p != 0)
        {
            ++p;
            continue;
        }
        if (p > pLine)
        {
            char* pLast = p[-1] == '\r' ? p - 1 : p;
            *pLast = 0;
            ++nLines;
            while (*pLine && IsSpace_140B2E5D0(*pLine) && pLine <= pLast)
                ++pLine;
            unsigned int n = (unsigned int)(pLast - pLine);
            if (n)
            {
                if (*pLine == '#')
                {
                    if (pLine[1] == '#' && !Directive(pLine + 2, n - 2))
                        return false;
                }
                else if (!(nMode == 0 ? ReadLine(pLine, n) : ReadLineAlt(pLine, n)))
                    return false;
            }
        }
        ++p;
        pLine = p;
    }
    if (!Finish())
        return false;
    return true;
}
