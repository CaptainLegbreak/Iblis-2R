// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140533A80Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

void sub_0000000140538590(void* pFirst, void* pLast);   // 0x0000000140538590

// 0x0000000140533A80
void sub_0000000140533A80(sub_0000000140533A80Strc* p)
{
    sub_0000000140538590(p->pBegin, p->pEnd);
    p->pEnd = p->pBegin;
}
