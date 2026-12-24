struct Pair_140F8BB20 { void* a; void* b; };
void* sub_0000000140FF9880(void* p, Pair_140F8BB20* v); // 0x0000000140FF9880
// 0x0000000140F8BB20
void* sub_0000000140F8BB20(void* p, const Pair_140F8BB20* v)
{
    Pair_140F8BB20 tmp = *v;
    return sub_0000000140FF9880(p, &tmp);
}
