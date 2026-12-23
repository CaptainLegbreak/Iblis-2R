struct Vec { char pad[0x38]; char* begin; char* end; };
struct Element_1408BF8D0;
void sub_00000001408BF8D0(Element_1408BF8D0* pFirst, Element_1408BF8D0* pLast);   // 0x00000001408BF8D0

// 0x00000001408B5F80
void sub_00000001408B5F80(Vec* v)
{
    sub_00000001408BF8D0((Element_1408BF8D0*)v->begin, (Element_1408BF8D0*)v->end);
    v->end = v->begin;
}
