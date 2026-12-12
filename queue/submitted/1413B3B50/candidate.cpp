// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Pair
{
    void* p0;
    void* p8;
};
void sub_00000001413B3920(Pair* pOut);   // 0x00000001413B3920

// 0x00000001413B3B50
Pair* sub_00000001413B3B50(void* pUnused, Pair* pOut)
{
    Pair tPair;
    sub_00000001413B3920(&tPair);
    pOut->p0 = tPair.p0;
    pOut->p8 = tPair.p8;
    return pOut;
}
