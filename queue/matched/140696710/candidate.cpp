int sub_00000001406966B0();   // 0x00000001406966B0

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

// 0x0000000140696710
Record* sub_0000000140696710(Record* pRecord)
{
    int n0 = sub_00000001406966B0();
    int n4 = sub_00000001406966B0();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
