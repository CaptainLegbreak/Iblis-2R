struct Block_1409A4740;
struct Pool_1409A4740;
void sub_00000001409A4740(Pool_1409A4740* pPool, Block_1409A4740* pBlock);   // 0x00000001409A4740
// iblis: differs its two real parameters, as in its own unit; the other units also pass what sits in r8 and r9
struct Object_1409C4E20;
void sub_00000001409C4E20(Object_1409C4E20* pThis);   // 0x00000001409C4E20

struct Releasable_1409C5D00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Object_1409C5D00
{
    char aPad000[0x68];
    Releasable_1409C5D00* p68;              // 0x68
    Releasable_1409C5D00* p70;              // 0x70
    Releasable_1409C5D00* p78;              // 0x78
    Releasable_1409C5D00* p80;              // 0x80
    Releasable_1409C5D00* p88;              // 0x88
    Releasable_1409C5D00* p90;              // 0x90
    char aPad098[0x110 - 0x98];
    Pool_1409A4740* pFirstPool;             // 0x110
    char aPad118[0x158 - 0x118];
    Block_1409A4740* pFirstBlock;           // 0x158
    char aPad160[0x188 - 0x160];
    Pool_1409A4740* pSecondPool;            // 0x188
    char aPad190[0x1D0 - 0x190];
    Block_1409A4740* pSecondBlock;          // 0x1D0
};

inline void SafeRelease_1409C5D00(Releasable_1409C5D00*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

// Gives the object's two blocks back to their pools and releases everything it holds.
// 0x00000001409C5D00
void sub_00000001409C5D00(Object_1409C5D00* pThis)
{
    sub_00000001409A4740(pThis->pFirstPool, pThis->pFirstBlock);
    sub_00000001409A4740(pThis->pSecondPool, pThis->pSecondBlock);
    sub_00000001409C4E20((Object_1409C4E20*)pThis);
    SafeRelease_1409C5D00(pThis->p68);
    SafeRelease_1409C5D00(pThis->p70);
    SafeRelease_1409C5D00(pThis->p78);
    SafeRelease_1409C5D00(pThis->p80);
    SafeRelease_1409C5D00(pThis->p88);
    SafeRelease_1409C5D00(pThis->p90);
}
