struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Span_140AA06B0
{
    const char* pData;
    unsigned long long nSize;
    Span_140AA06B0(const Span_140AA06B0& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Result_140AA06B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: the buffer is not owned
    char unk0x18[0xC0 - 0x18];
    int nFound;                             // 0xC0
    ~Result_140AA06B0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

Result_140AA06B0* sub_0000000140AA0BC0(Result_140AA06B0* pResult, Span_140AA06B0 tText, int nValue);   // 0x0000000140AA0BC0

// Runs 0x140AA0BC0 on a copy of the text and says whether its result reports a hit.
// 0x0000000140AA06B0
bool sub_0000000140AA06B0(Span_140AA06B0* pText, int nValue)
{
    Result_140AA06B0 tResult;
    sub_0000000140AA0BC0(&tResult, *pText, nValue);
    return tResult.nFound != 0;
}
