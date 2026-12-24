int sub_000000014054AE60();   // 0x000000014054AE60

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

// 0x000000014055C9E0
Record* sub_000000014055C9E0(Record* pRecord)
{
    int n0 = sub_000000014054AE60();
    int n4 = sub_000000014054AE60();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
