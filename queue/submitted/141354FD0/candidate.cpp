// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Pair
{
    void* p0;
    void* p8;
};
void sub_0000000141354790(Pair* pOut);   // 0x0000000141354790
// iblis: differs the shared pointer it returns, taken through the result pointer as a plain pair

// 0x0000000141354FD0
Pair* sub_0000000141354FD0(void* pUnused, Pair* pOut)
{
    Pair tPair;
    sub_0000000141354790(&tPair);
    pOut->p0 = tPair.p0;
    pOut->p8 = tPair.p8;
    return pOut;
}
