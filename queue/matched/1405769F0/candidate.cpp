// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_00000001405769F0Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Record;
void sub_0000000140597240(Record*first,Record*last);   // 0x0000000140597240

// 0x00000001405769F0
void sub_00000001405769F0(sub_00000001405769F0Strc* p)
{
    sub_0000000140597240((Record*)p->pBegin, (Record*)p->pEnd);
    p->pEnd = p->pBegin;
}
