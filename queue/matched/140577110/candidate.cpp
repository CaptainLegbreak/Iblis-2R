// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140577110Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

void sub_00000001405972F0(void* pFirst, void* pLast);   // 0x00000001405972F0

// 0x0000000140577110
void sub_0000000140577110(sub_0000000140577110Strc* p)
{
    sub_00000001405972F0(p->pBegin, p->pEnd);
    p->pEnd = p->pBegin;
}
