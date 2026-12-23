struct Vec { char pad[0x38]; char* begin; char* end; };
struct Element_140834E10;
void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast);   // 0x0000000140834E10

// 0x000000014082C6C0
void sub_000000014082C6C0(Vec* v)
{
    sub_0000000140834E10((Element_140834E10*)v->begin, (Element_140834E10*)v->end);
    v->end = v->begin;
}
