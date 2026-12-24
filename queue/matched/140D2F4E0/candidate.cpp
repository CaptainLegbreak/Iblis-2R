struct Obj140D2F4E0
{
    char pad0[0x90];
    volatile bool b90;   // non-original: volatile stands in for a likely std::atomic<bool> (movzx + test load)
};

// 0x0000000140D2F4E0
int sub_0000000140D2F4E0(Obj140D2F4E0* pThis, bool* pOut)
{
    *pOut = !pThis->b90;
    return 0;
}
