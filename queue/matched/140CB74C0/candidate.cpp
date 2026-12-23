struct Child_140CB74C0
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

struct D2Object140D33A80Strc
{
    unsigned char aUnknown00[0x58];
    Child_140CB74C0** ppChildren;   // 0x58
    unsigned long long nCount;      // 0x60
};

extern bool g_0000000141EAB004;   // 0x0000000141EAB004
void sub_0000000140CB8620(D2Object140D33A80Strc* pPanel);   // 0x0000000140CB8620
struct Owner_140CB8730;
void sub_0000000140CB8730(Owner_140CB8730* pThis);   // 0x0000000140CB8730

// Clears the pending flag, runs both update passes, then refreshes every active child.
// 0x0000000140CB74C0
void sub_0000000140CB74C0(D2Object140D33A80Strc* pManager)
{
    g_0000000141EAB004 = false;
    sub_0000000140CB8620(pManager);
    sub_0000000140CB8730((Owner_140CB8730*)pManager);
    for (Child_140CB74C0** it = pManager->ppChildren, **end = pManager->ppChildren + pManager->nCount; it != end; ++it)
    {
        Child_140CB74C0* pChild = *it;
        if (pChild->bActive)
            pChild->Refresh();
    }
}
