// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_00000001404C51E0Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_1404C9CF0;
void sub_00000001404C9CF0(Element_1404C9CF0* pFirst, Element_1404C9CF0* pLast);   // 0x00000001404C9CF0

// 0x00000001404C51E0
void sub_00000001404C51E0(sub_00000001404C51E0Strc* p)
{
    sub_00000001404C9CF0((Element_1404C9CF0*)p->pBegin, (Element_1404C9CF0*)p->pEnd);
    p->pEnd = p->pBegin;
}
