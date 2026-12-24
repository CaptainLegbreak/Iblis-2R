struct Pair_140F8BBC0 { void* a; void* b; };
void* sub_0000000140FFBB10(void* p, Pair_140F8BBC0* v); // 0x0000000140FFBB10
// 0x0000000140F8BBC0
void* sub_0000000140F8BBC0(void* p, const Pair_140F8BBC0* v)
{
    Pair_140F8BBC0 tmp = *v;
    return sub_0000000140FFBB10(p, &tmp);
}
