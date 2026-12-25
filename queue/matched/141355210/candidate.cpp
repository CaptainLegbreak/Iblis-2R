// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Pair
{
    void* p0;
    void* p8;
};
void sub_00000001413544A0(Pair* pOut);   // 0x00000001413544A0
// iblis: differs the shared pointer it returns, taken through the result pointer as a plain pair

// 0x0000000141355210
Pair* sub_0000000141355210(void* pUnused, Pair* pOut)
{
    Pair tPair;
    sub_00000001413544A0(&tPair);
    pOut->p0 = tPair.p0;
    pOut->p8 = tPair.p8;
    return pOut;
}
