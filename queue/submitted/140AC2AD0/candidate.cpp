typedef unsigned short UChar;

struct UnicodeString
{
    void* pVtbl;                            // 0x00
    short fLengthAndFlags;                  // 0x08
    UChar fStackBuffer[1];                  // 0x0A
    int fLength;                            // 0x0C
    char unk0x10[0x8];
    UChar* fArray;                          // 0x18

    int length() const
    {
        return fLengthAndFlags >= 0 ? fLengthAndFlags >> 5 : fLength;
    }
    const UChar* getArrayStart() const
    {
        return (fLengthAndFlags & 2) ? fStackBuffer : fArray;
    }
};

int sub_0000000140AC2B50(void* pThis, int nStart, int nLength, const UChar* pSrc, int nSrcStart, int nSrcLength);   // 0x0000000140AC2B50

// ICU UnicodeString overload that pins the source range to the source string and forwards its buffer.
// 0x0000000140AC2AD0
int sub_0000000140AC2AD0(void* pThis, int nStart, int nLength, const UnicodeString* pSrcText, int nSrcStart, int nSrcLength)
{
    int nLen = pSrcText->length();
    if (nSrcStart < 0)
        nSrcStart = 0;
    else if (nSrcStart > nLen)
        nSrcStart = nLen;
    if (nSrcLength < 0)
        nSrcLength = 0;
    else if (nSrcLength > nLen - nSrcStart)
        nSrcLength = nLen - nSrcStart;
    return sub_0000000140AC2B50(pThis, nStart, nLength, pSrcText->getArrayStart(), nSrcStart, nSrcLength);
}
