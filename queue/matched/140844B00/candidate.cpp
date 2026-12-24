struct Vec { char pad[0x38]; char* begin; char* end; };
struct Element_14084E3D0;
void sub_000000014084E3D0(Element_14084E3D0* pFirst, Element_14084E3D0* pLast);   // 0x000000014084E3D0

// 0x0000000140844B00
void sub_0000000140844B00(Vec* v)
{
    sub_000000014084E3D0((Element_14084E3D0*)v->begin, (Element_14084E3D0*)v->end);
    v->end = v->begin;
}
