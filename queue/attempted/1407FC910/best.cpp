struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct StringData_1407FC910 : Shared_0000000140614050
{
    int nLength;          // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    wchar_t* pHeap;       // 0x18
    wchar_t aInline[4];   // 0x20

    wchar_t* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

// A UTF-8 copy of a wide string.
struct Utf8String_1407FC910
{
    void* pData;

    Utf8String_1407FC910(const wchar_t* szText, unsigned int nLength, unsigned int nUtf8Length);   // 0x00000001407FCEA0
};

// The number of UTF-8 bytes a zero-terminated UTF-16 text needs; 0 when a high surrogate is not followed by a low one.
inline unsigned int Utf8Length_1407FC910(const wchar_t* szText)
{
    unsigned int nBytes = 0;
    if (!szText)
        return 0;
    for (const wchar_t* p = szText; *p; ++p)
    {
        unsigned short w = *p;
        unsigned int c = w;
        if ((unsigned short)(w & 0xFC00) == (unsigned short)0xD800)
        {
            ++p;
            unsigned short w2 = *p;
            if ((unsigned short)(w2 & 0xFC00) != (unsigned short)0xDC00)
                return 0;
            c = ((c & 0x3FF) << 10) + 0x10000 + (w2 & 0x3FF);
        }
        nBytes += c <= 0x7F ? 1 : c <= 0x7FF ? 2 : c <= 0xFFFF ? 3 : 4;
    }
    return nBytes;
}

struct SharedRef_0000000140614050
{
    StringData_1407FC910* pShared;

    const wchar_t* GetText() const
    {
        return pShared ? pShared->GetText() : nullptr;
    }

    unsigned int GetLength() const
    {
        return pShared ? pShared->nLength & 0x3FFFFFFF : 0;
    }

    Utf8String_1407FC910 sub_00000001407FC910() const;
};

// The string as UTF-8.
// 0x00000001407FC910
Utf8String_1407FC910 SharedRef_0000000140614050::sub_00000001407FC910() const
{
    unsigned int nLength = GetLength();
    const wchar_t* szText = GetText();
    return Utf8String_1407FC910(szText, nLength, Utf8Length_1407FC910(szText));
}
