// Reads a 64-bit unsigned integer from a stream: skips the white space, reads a word into a fixed string and parses it as decimal.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_141328210
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_141328210()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
    ~String_141328210()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct FixedString_141328000 : String_141328210
{
    char aFixed[32];                        // 0x28

    FixedString_141328000()
    {
        pData = aFixed;
        nCapacity = 0x800000000000001FULL;
        nSize = 0;
        *pData = 0;
    }
};

struct Ios_141328000
{
    void* pVtbl;                            // 0x00
    void* pBuffer;                          // 0x08
    int nState;                             // 0x10

    void Clear(int nNew)
    {
        nState = pBuffer ? nNew : nNew | 1;
    }
    void SetState(int nBits)
    {
        nState |= nBits;
        if (!pBuffer)
            nState |= 1;
    }
};

struct IStream_141328210 : virtual Ios_141328000
{
};

struct Sentry_141328000
{
    bool bOk;                               // 0x00

    Sentry_141328000(IStream_141328210& tStream, bool bNoSkip);   // 0x0000000140AAFF90
};

void sub_0000000141169910(IStream_141328210& tStream, String_141328210& tText);   // 0x0000000141169910
void sub_0000000141169800(IStream_141328210& tStream, String_141328210& tText);   // 0x0000000141169800

inline unsigned long long ParseDecimal_141328000(const char* pText, const char** ppEnd, bool* pbOverflow)
{
    const char* p = pText;
    unsigned char c = *p++;
    unsigned char cSign = c;
    while (c == ' ' || (unsigned char)(c - 9) <= 4)
    {
        c = *p++;
        cSign = c;
    }
    if (c == '+' || c == '-')
        c = *p++;
    bool bOverflow = false;
    unsigned long long nValue = 0;
    for (;;)
    {
        unsigned int nDigit;
        if ((unsigned char)(c - '0') <= 9)
            nDigit = (char)c - '0';
        else if ((unsigned char)(c - 'a') <= 25)
            nDigit = (char)c - 'a' + 10;
        else if ((unsigned char)(c - 'A') <= 25)
            nDigit = (char)c - 'A' + 10;
        else
            break;
        if (nDigit >= 10)
            break;
        if (nValue < 0x1999999999999999 || (nValue == 0x1999999999999999 && nDigit <= 5))
            nValue = nValue * 10 + nDigit;
        else
            bOverflow = true;
        c = *p++;
    }
    --p;
    if (bOverflow)
        nValue = 0xFFFFFFFFFFFFFFFF;
    if (cSign == '-' && !bOverflow)
        nValue = 0 - nValue;
    *ppEnd = p;
    *pbOverflow = bOverflow;
    return nValue;
}

// 0x0000000141328000
IStream_141328210& sub_0000000141328000(IStream_141328210& tStream, unsigned long long& nValue)
{
    Sentry_141328000 tSentry(tStream, false);
    if (tSentry.bOk)
    {
        // non-original: the alignment keeps the string on an 8-byte stack slot, as in the image
        __declspec(align(8)) FixedString_141328000 tText;
        sub_0000000141169910(tStream, tText);
        sub_0000000141169800(tStream, tText);
        const char* pEnd;
        bool bOverflow;
        nValue = ParseDecimal_141328000(tText.pData, &pEnd, &bOverflow);
        if (tText.nSize == 0 || pEnd != tText.pData + tText.nSize)
        {
            tStream.SetState(4);
            nValue = 0;
        }
        if (bOverflow)
            tStream.SetState(4);
    }
    return tStream;
}
