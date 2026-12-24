// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140508C50Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_140528A30;
void sub_0000000140528A30(Element_140528A30* pFirst, Element_140528A30* pLast);   // 0x0000000140528A30

// 0x0000000140508C50
void sub_0000000140508C50(sub_0000000140508C50Strc* p)
{
    sub_0000000140528A30((Element_140528A30*)p->pBegin, (Element_140528A30*)p->pEnd);
    p->pEnd = p->pBegin;
}
