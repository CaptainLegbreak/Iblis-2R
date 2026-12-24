// Re-addressed by port/twin.py from a hand-written source; the bytes decide.

struct Pair
{
    void* p0;
    void* p8;
};
void sub_00000001413255B0(Pair* pOut);   // 0x00000001413255B0

// 0x00000001413257E0
Pair* sub_00000001413257E0(void* pUnused, Pair* pOut)
{
    Pair tPair;
    sub_00000001413255B0(&tPair);
    pOut->p0 = tPair.p0;
    pOut->p8 = tPair.p8;
    return pOut;
}
