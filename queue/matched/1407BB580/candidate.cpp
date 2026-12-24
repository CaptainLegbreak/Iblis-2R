struct Vec { char pad[0x38]; char* begin; char* end; };
struct Element_1407C3CD0;
void sub_00000001407C3CD0(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast);   // 0x00000001407C3CD0

// 0x00000001407BB580
void sub_00000001407BB580(Vec* v)
{
    sub_00000001407C3CD0((Element_1407C3CD0*)v->begin, (Element_1407C3CD0*)v->end);
    v->end = v->begin;
}
