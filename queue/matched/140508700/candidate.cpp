// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140508700Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Entry1405289C0;
void sub_00000001405289C0(Entry1405289C0* pFirst, Entry1405289C0* pLast);   // 0x00000001405289C0

// 0x0000000140508700
void sub_0000000140508700(sub_0000000140508700Strc* p)
{
    sub_00000001405289C0((Entry1405289C0*)p->pBegin, (Entry1405289C0*)p->pEnd);
    p->pEnd = p->pBegin;
}
