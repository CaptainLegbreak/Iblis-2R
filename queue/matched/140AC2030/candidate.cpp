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

// ICU UnicodeString::getChar32Start: moves the offset back to the start of a surrogate pair, or 0 when out of range.
// 0x0000000140AC2030
int sub_0000000140AC2030(const UnicodeString* pString, int nOffset)
{
    if ((unsigned int)nOffset < (unsigned int)pString->length())
    {
        const UChar* pArray = pString->getArrayStart();
        if ((pArray[nOffset] & 0xFFFFFC00) == 0xDC00 && nOffset > 0 && (pArray[nOffset - 1] & 0xFFFFFC00) == 0xD800)
            --nOffset;
        return nOffset;
    }
    return 0;
}
