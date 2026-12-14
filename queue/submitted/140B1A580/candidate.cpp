struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Span_140B1A580
{
    const char* pData;
    unsigned long long nSize;
    Span_140B1A580(const Span_140B1A580& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Result_140B1A580
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
    char unk0x18[0xC0 - 0x18];
    int nFound;                             // 0xC0
    ~Result_140B1A580()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

Result_140B1A580* sub_0000000140B1AA90(Result_140B1A580* pResult, Span_140B1A580 tText, int nValue);   // 0x0000000140B1AA90

// Runs 0x140B1AA90 on a copy of the text and says whether its result reports a hit.
// 0x0000000140B1A580
bool sub_0000000140B1A580(Span_140B1A580* pText, int nValue)
{
    Result_140B1A580 tResult;
    sub_0000000140B1AA90(&tResult, *pText, nValue);
    return tResult.nFound != 0;
}
