struct Range_140FF2DC0 { void* pFirst; unsigned long long nSecond; Range_140FF2DC0() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FF2870(void* a, void* b, void* c, Range_140FF2DC0* pRange, void* d); // 0x0000000140FF2870
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FF2DC0
void* sub_0000000140FF2DC0(void* a, void* b, void* c, void* d)
{
    Range_140FF2DC0 tRange;
    return sub_0000000140FF2870(a, b, c, &tRange, d);
}
