struct Span_0000000140B3B330
{
    void* pData;
    int nCount;
};

struct Parser_0000000140B3B330
{
    char aPad0[0x18];
    Span_0000000140B3B330 first;    // 0x18
    char aPad1[0x8];
    Span_0000000140B3B330 second;   // 0x30
    char aPad2[0x28];
    Span_0000000140B3B330 third;    // 0x68
    char aPad3[0x18];
    Span_0000000140B3B330 savedFirst;    // 0x90
    Span_0000000140B3B330 savedSecond;   // 0xA0
    Span_0000000140B3B330 savedThird;    // 0xB0
    Parser_0000000140B3B330* pSavedBy;   // 0xC0
    bool Save();
};

// 0x0000000140B3B330
bool Parser_0000000140B3B330::Save()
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
