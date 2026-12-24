struct Range_140FE5170 { void* pFirst; unsigned long long nSecond; Range_140FE5170() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FE4A30(void* a, void* b, void* c, Range_140FE5170* pRange, void* d); // 0x0000000140FE4A30
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FE5170
void* sub_0000000140FE5170(void* a, void* b, void* c, void* d)
{
    Range_140FE5170 tRange;
    return sub_0000000140FE4A30(a, b, c, &tRange, d);
}
