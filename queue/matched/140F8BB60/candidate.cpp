struct Pair_140F8BB60 { void* a; void* b; };
void* sub_0000000140FFA820(void* p, Pair_140F8BB60* v); // 0x0000000140FFA820
// 0x0000000140F8BB60
void* sub_0000000140F8BB60(void* p, const Pair_140F8BB60* v)
{
    Pair_140F8BB60 tmp = *v;
    return sub_0000000140FFA820(p, &tmp);
}
