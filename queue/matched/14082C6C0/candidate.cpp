struct Vec { char pad[0x38]; char* begin; char* end; };
void sub_0000000140834E10(char* first, char* last);   // 0x0000000140834E10

// 0x000000014082C6C0
void sub_000000014082C6C0(Vec* v)
{
    sub_0000000140834E10(v->begin, v->end);
    v->end = v->begin;
}
