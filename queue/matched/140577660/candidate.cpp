// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140577660Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_140597360;
void sub_0000000140597360(Element_140597360* pFirst, Element_140597360* pLast);   // 0x0000000140597360

// 0x0000000140577660
void sub_0000000140577660(sub_0000000140577660Strc* p)
{
    sub_0000000140597360((Element_140597360*)p->pBegin, (Element_140597360*)p->pEnd);
    p->pEnd = p->pBegin;
}
