// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140574F10Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_140597160;
void sub_0000000140597160(Element_140597160* pFirst, Element_140597160* pLast);   // 0x0000000140597160

// 0x0000000140574F10
void sub_0000000140574F10(sub_0000000140574F10Strc* p)
{
    sub_0000000140597160((Element_140597160*)p->pBegin, (Element_140597160*)p->pEnd);
    p->pEnd = p->pBegin;
}
