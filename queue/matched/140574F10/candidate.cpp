// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140574F10Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

void sub_0000000140597160(void* pFirst, void* pLast);   // 0x0000000140597160

// 0x0000000140574F10
void sub_0000000140574F10(sub_0000000140574F10Strc* p)
{
    sub_0000000140597160(p->pBegin, p->pEnd);
    p->pEnd = p->pBegin;
}
