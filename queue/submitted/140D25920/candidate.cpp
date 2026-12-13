// Changes the item's state unless it is unchanged or the item is disabled; when asked, tells a waiting parent and the parent's owner.
struct Parent_0000000140D25920
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Refresh(bool bNow);
    char unk0x08[0x20];
    unsigned char nMode;   // 0x28
};

struct Item_0000000140D25920
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void OnChanged(bool bOn);
    unsigned char nKind;   // 0x08
    char unk0x09[0x1F];
    unsigned char nState;   // 0x28
    char unk0x29[0x07];
    Parent_0000000140D25920* pParent;   // 0x30
};

// 0x0000000140D25920
void sub_0000000140D25920(Item_0000000140D25920* pThis, unsigned char nState, bool bNotify)
{
    if (nState == pThis->nState || pThis->nKind == 3)
    {
        return;
    }
    pThis->nState = nState;
    if (!bNotify || !pThis->pParent)
    {
        return;
    }
    if (pThis->pParent->nMode == 2)
    {
        pThis->OnChanged(nState == 1);
    }
    pThis->pParent->Refresh(true);
}
