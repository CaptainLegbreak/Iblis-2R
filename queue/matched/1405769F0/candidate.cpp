// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_00000001405769F0Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

void sub_0000000140597240(void* pFirst, void* pLast);   // 0x0000000140597240

// 0x00000001405769F0
void sub_00000001405769F0(sub_00000001405769F0Strc* p)
{
    sub_0000000140597240(p->pBegin, p->pEnd);
    p->pEnd = p->pBegin;
}
