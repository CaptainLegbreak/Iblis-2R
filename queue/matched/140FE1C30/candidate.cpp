struct Range_140FE1C30 { void* pFirst; unsigned long long nSecond; Range_140FE1C30() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FE1760(void* a, void* b, void* c, Range_140FE1C30* pRange, void* d); // 0x0000000140FE1760
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FE1C30
void* sub_0000000140FE1C30(void* a, void* b, void* c, void* d)
{
    Range_140FE1C30 tRange;
    return sub_0000000140FE1760(a, b, c, &tRange, d);
}
