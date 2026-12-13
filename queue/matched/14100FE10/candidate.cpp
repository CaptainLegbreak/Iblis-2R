struct Pair_14100FE10 { void* a; void* b; };
void* sub_000000014107E200(void* p, Pair_14100FE10* v); // 0x000000014107E200
// 0x000000014100FE10
void* sub_000000014100FE10(void* p, const Pair_14100FE10* v)
{
    Pair_14100FE10 tmp = *v;
    return sub_000000014107E200(p, &tmp);
}
