// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140576590Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

void sub_00000001405971E0(void* pFirst, void* pLast);   // 0x00000001405971E0

// 0x0000000140576590
void sub_0000000140576590(sub_0000000140576590Strc* p)
{
    sub_00000001405971E0(p->pBegin, p->pEnd);
    p->pEnd = p->pBegin;
}
