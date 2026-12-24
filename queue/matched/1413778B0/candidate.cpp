struct Pair
{
    void* pFirst;
    void* pSecond;
};
struct Shared_141376B10;
Shared_141376B10* sub_0000000141376B10(Shared_141376B10* pResult);   // 0x0000000141376B10

// 0x00000001413778B0
Pair* sub_00000001413778B0(void* pThis, Pair* pOut)
{
    Pair tPair;
    sub_0000000141376B10((Shared_141376B10*)&tPair);
    pOut->pFirst = tPair.pFirst;
    pOut->pSecond = tPair.pSecond;
    return pOut;
}
