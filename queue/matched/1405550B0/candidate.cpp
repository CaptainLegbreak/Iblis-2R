int sub_000000014052C4C0();   // 0x000000014052C4C0

struct Span
{
    void* pFirst;
    unsigned long long nSecond;
};

struct Record
{
    int n0;
    int n4;
    Span tSpan;
};

inline Span EmptySpan()
{
    Span tSpan;
    tSpan.pFirst = nullptr;
    tSpan.nSecond = 0;
    return tSpan;
}

// 0x00000001405550B0
Record* sub_00000001405550B0(Record* pRecord)
{
    int n0 = sub_000000014052C4C0();
    int n4 = sub_000000014052C4C0();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
