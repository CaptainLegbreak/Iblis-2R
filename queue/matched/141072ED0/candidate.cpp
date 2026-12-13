struct Range_141072ED0 { void* pFirst; unsigned long long nSecond; Range_141072ED0() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141072A40(void* a, void* b, void* c, Range_141072ED0* pRange, void* d); // 0x0000000141072A40
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000141072ED0
void* sub_0000000141072ED0(void* a, void* b, void* c, void* d)
{
    Range_141072ED0 tRange;
    return sub_0000000141072A40(a, b, c, &tRange, d);
}
