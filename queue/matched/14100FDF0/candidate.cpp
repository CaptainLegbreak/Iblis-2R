struct Pair_14100FDF0 { void* a; void* b; };
void* sub_000000014107DB50(void* p, Pair_14100FDF0* v); // 0x000000014107DB50
// 0x000000014100FDF0
void* sub_000000014100FDF0(void* p, const Pair_14100FDF0* v)
{
    Pair_14100FDF0 tmp = *v;
    return sub_000000014107DB50(p, &tmp);
}
