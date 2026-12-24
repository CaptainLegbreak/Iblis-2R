struct Span_0000000140AC1370
{
    void* pData;
    int nCount;
};

struct Parser_0000000140AC1370
{
    char aPad0[0x18];
    Span_0000000140AC1370 first;    // 0x18
    char aPad1[0x8];
    Span_0000000140AC1370 second;   // 0x30
    char aPad2[0x28];
    Span_0000000140AC1370 third;    // 0x68
    char aPad3[0x18];
    Span_0000000140AC1370 savedFirst;    // 0x90
    Span_0000000140AC1370 savedSecond;   // 0xA0
    Span_0000000140AC1370 savedThird;    // 0xB0
    Parser_0000000140AC1370* pSavedBy;   // 0xC0
    bool Save();
};

// 0x0000000140AC1370
bool Parser_0000000140AC1370::Save()
{
    savedFirst.pData = first.pData;
    savedFirst.nCount = first.nCount;
    savedSecond.pData = second.pData;
    savedSecond.nCount = second.nCount;
    savedThird.pData = third.pData;
    savedThird.nCount = third.nCount;
    pSavedBy = this;
    return true;
}
