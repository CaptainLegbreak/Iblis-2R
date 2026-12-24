// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140506500Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_140528830;
void sub_0000000140528830(Element_140528830* pFirst, Element_140528830* pLast);   // 0x0000000140528830

// 0x0000000140506500
void sub_0000000140506500(sub_0000000140506500Strc* p)
{
    sub_0000000140528830((Element_140528830*)p->pBegin, (Element_140528830*)p->pEnd);
    p->pEnd = p->pBegin;
}
