struct sub_0000000140D27E70_Target
{
    unsigned char pad0[0xA8];
    void* pData;
};

struct sub_0000000140D27E70_Item
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetState(int nState);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual int GetId();
    unsigned char nType;
    unsigned char pad9[0x2F];
    sub_0000000140D27E70_Target* pTarget;
};

bool sub_000000014013F370(sub_0000000140D27E70_Target* pTarget, int nId); // 0x000000014013F370

// 0x0000000140D27E70
void sub_0000000140D27E70(void* pThis, sub_0000000140D27E70_Item* pItem)
{
    sub_0000000140D27E70_Target* pTarget = pItem->pTarget;
    if (pTarget && pItem->nType == 2 && pTarget->pData)
    {
        if (!sub_000000014013F370(pTarget, pItem->GetId()))
            pItem->SetState(0);
    }
}
