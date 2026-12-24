struct Range_140FDD4F0 { void* pFirst; unsigned long long nSecond; Range_140FDD4F0() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FDD050(void* a, void* b, void* c, Range_140FDD4F0* pRange, void* d); // 0x0000000140FDD050
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FDD4F0
void* sub_0000000140FDD4F0(void* a, void* b, void* c, void* d)
{
    Range_140FDD4F0 tRange;
    return sub_0000000140FDD050(a, b, c, &tRange, d);
}
