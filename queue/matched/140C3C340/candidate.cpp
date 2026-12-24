struct Child_140C3C340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Refresh();   // 0x38
    unsigned char aUnknown08[0x48];
    bool bActive;             // 0x50
};

struct D2Object140CB0CD0Strc
{
    unsigned char aUnknown00[0x58];
    Child_140C3C340** ppChildren;   // 0x58
    unsigned long long nCount;      // 0x60
};

extern bool g_0000000141DBBC2C;   // 0x0000000141DBBC2C
void sub_0000000140C3D3E0(D2Object140CB0CD0Strc* pPanel);   // 0x0000000140C3D3E0
struct Owner_140C3D4F0;
void sub_0000000140C3D4F0(Owner_140C3D4F0* pThis);   // 0x0000000140C3D4F0

// Clears the pending flag, runs both update passes, then refreshes every active child.
// 0x0000000140C3C340
void sub_0000000140C3C340(D2Object140CB0CD0Strc* pManager)
{
    g_0000000141DBBC2C = false;
    sub_0000000140C3D3E0(pManager);
    sub_0000000140C3D4F0((Owner_140C3D4F0*)pManager);
    for (Child_140C3C340** it = pManager->ppChildren, **end = pManager->ppChildren + pManager->nCount; it != end; ++it)
    {
        Child_140C3C340* pChild = *it;
        if (pChild->bActive)
            pChild->Refresh();
    }
}
