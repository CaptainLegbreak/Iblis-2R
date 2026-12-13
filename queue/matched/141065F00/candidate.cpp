struct Range_141065F00 { void* pFirst; unsigned long long nSecond; Range_141065F00() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141065A30(void* a, void* b, void* c, Range_141065F00* pRange, void* d); // 0x0000000141065A30
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000141065F00
void* sub_0000000141065F00(void* a, void* b, void* c, void* d)
{
    Range_141065F00 tRange;
    return sub_0000000141065A30(a, b, c, &tRange, d);
}
