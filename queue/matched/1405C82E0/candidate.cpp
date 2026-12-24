int sub_00000001405C9300();   // 0x00000001405C9300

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

// 0x00000001405C82E0
Record* sub_00000001405C82E0(Record* pRecord)
{
    int n0 = sub_00000001405C9300();
    int n4 = sub_00000001405C9300();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
