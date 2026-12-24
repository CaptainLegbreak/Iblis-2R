// A vector's clear(): destroy [begin, end), then end = begin.
struct sub_0000000140507B80Strc
{
    char pad0[0x38];
    void* pBegin;
    void* pEnd;
};

struct Element_1405288B0;
void sub_00000001405288B0(Element_1405288B0* pFirst, Element_1405288B0* pLast);   // 0x00000001405288B0

// 0x0000000140507B80
void sub_0000000140507B80(sub_0000000140507B80Strc* p)
{
    sub_00000001405288B0((Element_1405288B0*)p->pBegin, (Element_1405288B0*)p->pEnd);
    p->pEnd = p->pBegin;
}
