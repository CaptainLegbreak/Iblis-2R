struct Pair_14100FE90 { void* a; void* b; };
void* sub_000000014107FDE0(void* p, Pair_14100FE90* v); // 0x000000014107FDE0
// 0x000000014100FE90
void* sub_000000014100FE90(void* p, const Pair_14100FE90* v)
{
    Pair_14100FE90 tmp = *v;
    return sub_000000014107FDE0(p, &tmp);
}
