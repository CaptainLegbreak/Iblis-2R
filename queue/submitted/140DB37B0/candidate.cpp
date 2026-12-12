struct Obj140DB37B0
{
    char pad0[0x90];
    volatile bool b90;   // non-original: volatile stands in for a likely std::atomic<bool> (movzx + test load)
};

// 0x0000000140DB37B0
int sub_0000000140DB37B0(Obj140DB37B0* pThis, bool* pOut)
{
    *pOut = !pThis->b90;
    return 0;
}
