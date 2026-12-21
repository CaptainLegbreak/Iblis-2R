// Builds the same path as 141146070, reads the file at that path into a string (0x141133720) and writes the
// text to the stream; returns whether the read worked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890() : pData(nullptr), nSize(0), nCapacity(0) {}

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Base_141146070;
String_140035890 sub_0000000141166AF0();   // 0x0000000141166AF0
String_140035890 sub_0000000141134310(Base_141146070* pBase, const String_140035890& sName);   // 0x0000000141134310
bool sub_0000000141133720(const char* szPath, String_140035890* pText);   // 0x0000000141133720
struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

inline String_140035890 MakePath_141146130(Base_141146070* pBase)
{
    String_140035890 sName = sub_0000000141166AF0();
    return sub_0000000141134310(pBase, sName);
}

inline bool ReadText_141146130(const char* szPath, sub_0000000140326C60_Stream* pOut)
{
    String_140035890 sText;
    if (!sub_0000000141133720(szPath, &sText))
        return false;
    sub_0000000140326C60(pOut, sText.pData, sText.nSize);
    return true;
}

// 0x0000000141146130
bool sub_0000000141146130(Base_141146070* pBase, sub_0000000140326C60_Stream* pOut)
{
    bool bResult = ReadText_141146130(MakePath_141146130(pBase).pData, pOut);
    return bResult;
}
