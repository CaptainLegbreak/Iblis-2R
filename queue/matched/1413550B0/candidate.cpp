// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Pair
{
    void* p0;
    void* p8;
};
void sub_00000001413546E0(Pair* pOut);   // 0x00000001413546E0
// iblis: differs the shared pointer it returns, taken through the result pointer as a plain pair

// 0x00000001413550B0
Pair* sub_00000001413550B0(void* pUnused, Pair* pOut)
{
    Pair tPair;
    sub_00000001413546E0(&tPair);
    pOut->p0 = tPair.p0;
    pOut->p8 = tPair.p8;
    return pOut;
}
