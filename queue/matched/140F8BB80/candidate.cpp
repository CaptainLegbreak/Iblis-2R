struct Pair_140F8BB80 { void* a; void* b; };
void* sub_0000000140FFAC40(void* p, Pair_140F8BB80* v); // 0x0000000140FFAC40
// 0x0000000140F8BB80
void* sub_0000000140F8BB80(void* p, const Pair_140F8BB80* v)
{
    Pair_140F8BB80 tmp = *v;
    return sub_0000000140FFAC40(p, &tmp);
}
