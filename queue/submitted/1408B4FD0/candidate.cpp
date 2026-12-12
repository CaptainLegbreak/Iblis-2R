int sub_00000001408B5340();   // 0x00000001408B5340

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

// 0x00000001408B4FD0
Record* sub_00000001408B4FD0(Record* pRecord)
{
    int n0 = sub_00000001408B5340();
    int n4 = sub_00000001408B5340();
    pRecord->n0 = n0;
    Span tSpan = EmptySpan();
    pRecord->n4 = n4;
    pRecord->tSpan = tSpan;
    return pRecord;
}
