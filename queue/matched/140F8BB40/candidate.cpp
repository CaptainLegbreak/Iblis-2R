struct Pair_140F8BB40 { void* a; void* b; };
void* sub_0000000140FF9F30(void* p, Pair_140F8BB40* v); // 0x0000000140FF9F30
// 0x0000000140F8BB40
void* sub_0000000140F8BB40(void* p, const Pair_140F8BB40* v)
{
    Pair_140F8BB40 tmp = *v;
    return sub_0000000140FF9F30(p, &tmp);
}
