struct Range_1410617C0 { void* pFirst; unsigned long long nSecond; Range_1410617C0() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000141061320(void* a, void* b, void* c, Range_1410617C0* pRange, void* d); // 0x0000000141061320
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x00000001410617C0
void* sub_00000001410617C0(void* a, void* b, void* c, void* d)
{
    Range_1410617C0 tRange;
    return sub_0000000141061320(a, b, c, &tRange, d);
}
