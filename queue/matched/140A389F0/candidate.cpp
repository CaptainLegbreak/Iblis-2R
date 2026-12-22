struct Block_140A17350;
struct Pool_140A17350;
void sub_0000000140A17350(Pool_140A17350* pPool, Block_140A17350* pBlock);   // 0x0000000140A17350
// iblis: differs its two real parameters, as in its own unit; the other units also pass what sits in r8 and r9
struct Object_140A37B10;
void sub_0000000140A37B10(Object_140A37B10* pThis);   // 0x0000000140A37B10

struct Releasable_140A389F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_140A389F0
{
    char aPad000[0x68];
    Releasable_140A389F0* p68;              // 0x68
    Releasable_140A389F0* p70;              // 0x70
    Releasable_140A389F0* p78;              // 0x78
    Releasable_140A389F0* p80;              // 0x80
    Releasable_140A389F0* p88;              // 0x88
    Releasable_140A389F0* p90;              // 0x90
    char aPad098[0x110 - 0x98];
    Pool_140A17350* pFirstPool;             // 0x110
    char aPad118[0x158 - 0x118];
    Block_140A17350* pFirstBlock;           // 0x158
    char aPad160[0x188 - 0x160];
    Pool_140A17350* pSecondPool;            // 0x188
    char aPad190[0x1D0 - 0x190];
    Block_140A17350* pSecondBlock;          // 0x1D0
};

inline void SafeRelease_140A389F0(Releasable_140A389F0*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

// Gives the object's two blocks back to their pools and releases everything it holds.
// 0x0000000140A389F0
void sub_0000000140A389F0(Object_140A389F0* pThis)
{
    sub_0000000140A17350(pThis->pFirstPool, pThis->pFirstBlock);
    sub_0000000140A17350(pThis->pSecondPool, pThis->pSecondBlock);
    sub_0000000140A37B10((Object_140A37B10*)pThis);
    SafeRelease_140A389F0(pThis->p68);
    SafeRelease_140A389F0(pThis->p70);
    SafeRelease_140A389F0(pThis->p78);
    SafeRelease_140A389F0(pThis->p80);
    SafeRelease_140A389F0(pThis->p88);
    SafeRelease_140A389F0(pThis->p90);
}
