struct Range_140FD1DB0 { void* pFirst; unsigned long long nSecond; Range_140FD1DB0() : pFirst(nullptr), nSecond(0) {} };
void* sub_0000000140FD1A60(void* a, void* b, void* c, Range_140FD1DB0* pRange, void* d); // 0x0000000140FD1A60
// iblis: differs the autogen register-forwarding thunk beside this function declares the callee void(); this caller passes five arguments

// 0x0000000140FD1DB0
void* sub_0000000140FD1DB0(void* a, void* b, void* c, void* d)
{
    Range_140FD1DB0 tRange;
    return sub_0000000140FD1A60(a, b, c, &tRange, d);
}
