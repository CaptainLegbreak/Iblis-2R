struct Obj14016E810
{
    char pad0[0x10];
    bool b10;
    char pad11[7];
    void* p18;
};

// 0x000000014016E810
Obj14016E810* sub_000000014016E810(Obj14016E810* pThis)
{
    pThis->b10 = false;
    pThis->p18 = nullptr;
    return pThis;
}
