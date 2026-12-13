struct Pair_14100FE50 { void* a; void* b; };
void* sub_000000014107EF10(void* p, Pair_14100FE50* v); // 0x000000014107EF10
// 0x000000014100FE50
void* sub_000000014100FE50(void* p, const Pair_14100FE50* v)
{
    Pair_14100FE50 tmp = *v;
    return sub_000000014107EF10(p, &tmp);
}
