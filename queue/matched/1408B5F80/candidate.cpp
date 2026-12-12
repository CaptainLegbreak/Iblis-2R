struct Vec { char pad[0x38]; char* begin; char* end; };
void sub_00000001408BF8D0(char* first, char* last);   // 0x00000001408BF8D0

// 0x00000001408B5F80
void sub_00000001408B5F80(Vec* v)
{
    sub_00000001408BF8D0(v->begin, v->end);
    v->end = v->begin;
}
