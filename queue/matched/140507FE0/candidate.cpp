// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140507FE0Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Record;
void sub_0000000140528910(Record*first,Record*last);   // 0x0000000140528910

// 0x0000000140507FE0
void sub_0000000140507FE0(sub_0000000140507FE0Strc* p)
{
    sub_0000000140528910((Record*)p->pBegin, (Record*)p->pEnd);
    p->pEnd = p->pBegin;
}
