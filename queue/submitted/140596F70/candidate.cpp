int sub_000000014059B3D0();   // 0x000000014059B3D0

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

// 0x0000000140596F70
Record* sub_0000000140596F70(Record* pRecord)
{
    int n0 = sub_000000014059B3D0();
    int n4 = sub_000000014059B3D0();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
