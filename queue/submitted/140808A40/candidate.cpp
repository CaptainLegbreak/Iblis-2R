// Writes a string to a stream with its length in front: one to four bytes, big end first, the top bits of the first
// byte telling how many follow. A longer string is cut to 0x1FFFFFFF bytes.
struct StringData_140808A40
{
    char p00[0x10];
    int nLength;                            // 0x10: 30 bits of length; negative: the text is kept elsewhere
    char p14[0x0C];
    union
    {
        const char* pText;                  // 0x20
        char aText[8];
    };

    const char* Text() const { return nLength < 0 ? pText : aText; }
};
struct String_140808A40
{
    StringData_140808A40* pData;

    unsigned int Length() const { return pData ? pData->nLength & 0x3FFFFFFF : 0; }
    const char* Text() const { return pData ? pData->Text() : nullptr; }
};
struct Stream_140808A40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual unsigned long long Write(const void* pData, unsigned long long nSize);

    bool WriteByte(const unsigned char& nByte) { return Write(&nByte, 1) == 1; }
};

// 0x0000000140808A40
bool sub_0000000140808A40(Stream_140808A40* pStream, const String_140808A40& tText)
{
    unsigned int nLength = tText.Length();
    if (nLength > 0x1FFFFFFF)
        nLength = 0x1FFFFFFF;
    unsigned char aBytes[4];
    if (nLength == 0)
    {
        aBytes[0] = 0;
        if (!pStream->WriteByte(aBytes[0]))
            return false;
        return true;
    }
    aBytes[3] = (unsigned char)nLength;
    aBytes[2] = (unsigned char)(nLength >> 8);
    aBytes[1] = (unsigned char)(nLength >> 16);
    aBytes[0] = (unsigned char)(nLength >> 24);
    if (nLength > 0x7F)
    {
        if (nLength > 0x3FFF)
        {
            if (nLength > 0x1FFFFF)
            {
                aBytes[0] |= 0xE0;
                if (!pStream->WriteByte(aBytes[0]))
                    return false;
            }
            else
                aBytes[1] |= 0xC0;
            if (!pStream->WriteByte(aBytes[1]))
                return false;
        }
        else
            aBytes[2] |= 0x80;
        if (!pStream->WriteByte(aBytes[2]))
            return false;
    }
    if (!pStream->WriteByte(aBytes[3]))
        return false;
    auto pfnWrite = (*(unsigned long long (***)(Stream_140808A40*, const void*, unsigned long long))pStream)[9];
    if (pfnWrite(pStream, tText.Text(), nLength) != nLength)
        return false;
    return true;
}
