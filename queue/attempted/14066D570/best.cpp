struct Part_14066D570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update();
};

struct Child_14066D570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Update();

    char a08[0x48];
    bool bActive;                           // 0x50
};

struct Point_14066D570
{
    int nX;
    int nY;
};

struct Widget_14066D570
{
    char a000[0x58];
    Child_14066D570** ppChildren;           // 0x058
    unsigned long long nChildren;           // 0x060
    char a068[0x578 - 0x68];
    bool bLayoutDirty;                      // 0x578
    bool bPending;                          // 0x579
    char a57A[0x06];
    Part_14066D570 tFirst;                  // 0x580
    char a588[0x610 - 0x588];
    int n610;                               // 0x610
    char a614[0x6E8 - 0x614];
    int n6E8;                               // 0x6E8
    int n6EC;                               // 0x6EC
    char a6F0[0x718 - 0x6F0];
    Part_14066D570 tSecond;                 // 0x718
    char a720[0x788 - 0x720];
    Point_14066D570 tPos;                   // 0x788
    char a790[0x948 - 0x790];
    Point_14066D570 tAlt;                   // 0x948
    Point_14066D570 tBase;                  // 0x950
    char a958[0x9C0 - 0x958];
    Point_14066D570 tOffset;                // 0x9C0
};

// Applies a pending layout, then updates the two parts and every active child.
// 0x000000014066D570
void sub_000000014066D570(Widget_14066D570* pThis)
{
    if (pThis->bPending)
    {
        pThis->bPending = false;
        if (pThis->bLayoutDirty)
        {
            int nIndex = pThis->n6E8;
            bool bSame = nIndex == pThis->n6EC;
            int nOffsetX = pThis->tOffset.nX;
            pThis->n610 = nIndex;
            int nOffsetY = pThis->tOffset.nY;
            int nX = pThis->tBase.nX;
            int nY = pThis->tBase.nY;
            if (bSame)
            {
                nY += pThis->tAlt.nY;
                nX += pThis->tAlt.nX;
            }
            pThis->tPos.nX = nOffsetX + nX;
            pThis->tPos.nY = nOffsetY + nY;
            pThis->bLayoutDirty = false;
        }
    }
    pThis->tFirst.Update();
    pThis->tSecond.Update();
    Child_14066D570** ppEnd = pThis->ppChildren + pThis->nChildren;
    for (Child_14066D570** pp = pThis->ppChildren; pp != ppEnd; ++pp)
    {
        Child_14066D570* pChild = *pp;
        if (pChild->bActive)
            pChild->Update();
    }
}
