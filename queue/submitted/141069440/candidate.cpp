struct Range_141069440 { void* pFirst; unsigned long long nSecond; Range_141069440() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141068D00(void* a, void* b, void* c, Range_141069440* pRange, void* d); // 0x0000000141068D00
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000141069440
void* sub_0000000141069440(void* a, void* b, void* c, void* d)
{
    Range_141069440 tRange;
    return sub_0000000141068D00(a, b, c, &tRange, d);
}
