struct Range_141056080 { void* pFirst; unsigned long long nSecond; Range_141056080() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141055D30(void* a, void* b, void* c, Range_141056080* pRange, void* d); // 0x0000000141055D30
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000141056080
void* sub_0000000141056080(void* a, void* b, void* c, void* d)
{
    Range_141056080 tRange;
    return sub_0000000141055D30(a, b, c, &tRange, d);
}
