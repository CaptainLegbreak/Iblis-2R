struct Pair_14100FE30 { void* a; void* b; };
void* sub_000000014107EAF0(void* p, Pair_14100FE30* v); // 0x000000014107EAF0
// 0x000000014100FE30
void* sub_000000014100FE30(void* p, const Pair_14100FE30* v)
{
    Pair_14100FE30 tmp = *v;
    return sub_000000014107EAF0(p, &tmp);
}
