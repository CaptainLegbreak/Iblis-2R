struct Range_141077090 { void* pFirst; unsigned long long nSecond; Range_141077090() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141076B40(void* a, void* b, void* c, Range_141077090* pRange, void* d); // 0x0000000141076B40
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000141077090
void* sub_0000000141077090(void* a, void* b, void* c, void* d)
{
    Range_141077090 tRange;
    return sub_0000000141076B40(a, b, c, &tRange, d);
}
