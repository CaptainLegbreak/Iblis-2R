struct Range_140FEEC00 { void* pFirst; unsigned long long nSecond; Range_140FEEC00() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FEE770(void* a, void* b, void* c, Range_140FEEC00* pRange, void* d); // 0x0000000140FEE770
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FEEC00
void* sub_0000000140FEEC00(void* a, void* b, void* c, void* d)
{
    Range_140FEEC00 tRange;
    return sub_0000000140FEE770(a, b, c, &tRange, d);
}
