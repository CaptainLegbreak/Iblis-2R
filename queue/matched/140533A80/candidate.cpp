// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140533A80Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_140538590;
void sub_0000000140538590(Element_140538590* pFirst, Element_140538590* pLast);   // 0x0000000140538590

// 0x0000000140533A80
void sub_0000000140533A80(sub_0000000140533A80Strc* p)
{
    sub_0000000140538590((Element_140538590*)p->pBegin, (Element_140538590*)p->pEnd);
    p->pEnd = p->pBegin;
}
