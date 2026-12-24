int sub_000000014054A920();   // 0x000000014054A920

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

// 0x000000014055D7E0
Record* sub_000000014055D7E0(Record* pRecord)
{
    int n0 = sub_000000014054A920();
    int n4 = sub_000000014054A920();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
