// Appends the object's text member to another string and returns that string.
struct Text_140A91FB0;
Text_140A91FB0* sub_0000000140A49150(Text_140A91FB0* pString, const wchar_t* pszText, int nStart, int nLength);   // 0x0000000140A49150
// iblis: differs returns the target string, which this caller passes back as its own result

struct Text_140A91FB0
{
    const void* pVtbl;   // 0x00
    short nLengthAndFlags;   // 0x08
    wchar_t aBuffer[1];   // 0x0A
    int nLength;   // 0x0C
    int nCapacity;   // 0x10
    wchar_t* pArray;   // 0x18

    bool HasShortLength() const { return nLengthAndFlags >= 0; }
    int GetShortLength() const { return nLengthAndFlags >> 5; }
    int Length() const { return HasShortLength() ? GetShortLength() : nLength; }
    const wchar_t* Chars() const { return (nLengthAndFlags & 2) ? aBuffer : pArray; }
    void PinIndices(int& nStart, int& nCount) const
    {
        int nLen = Length();
        if (nStart < 0)
            nStart = 0;
        else if (nStart > nLen)
            nStart = nLen;
        if (nCount < 0)
            nCount = 0;
        else if (nCount > nLen - nStart)
            nCount = nLen - nStart;
    }
    Text_140A91FB0& DoAppend(const Text_140A91FB0& src, int nStart, int nCount)
    {
        if (nCount == 0)
            return *this;
        src.PinIndices(nStart, nCount);
        return *sub_0000000140A49150(this, src.Chars(), nStart, nCount);
    }
    Text_140A91FB0& Append(const Text_140A91FB0& src) { return DoAppend(src, 0, src.Length()); }
};

struct Object_140A91FB0
{
    char unk0x00[0x50];
    Text_140A91FB0 text;   // 0x50
};

// 0x0000000140A91FB0
Text_140A91FB0* sub_0000000140A91FB0(const Object_140A91FB0* pThis, Text_140A91FB0* pTarget)
{
    return &pTarget->Append(pThis->text);
}
