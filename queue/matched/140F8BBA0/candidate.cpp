struct Pair_140F8BBA0 { void* a; void* b; };
void* sub_0000000140FFB150(void* p, Pair_140F8BBA0* v); // 0x0000000140FFB150
// 0x0000000140F8BBA0
void* sub_0000000140F8BBA0(void* p, const Pair_140F8BBA0* v)
{
    Pair_140F8BBA0 tmp = *v;
    return sub_0000000140FFB150(p, &tmp);
}
