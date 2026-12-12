struct Pair_14100FE70 { void* a; void* b; };
void* sub_000000014107F420(void* p, Pair_14100FE70* v); // 0x000000014107F420
// 0x000000014100FE70
void* sub_000000014100FE70(void* p, const Pair_14100FE70* v)
{
    Pair_14100FE70 tmp = *v;
    return sub_000000014107F420(p, &tmp);
}
