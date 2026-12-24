struct Owner_140119F30
{
    unsigned char pad0[0xA8];
    void* pData;
};

struct sub_0000000140CA5260_Item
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
    Owner_140119F30* pTarget;
};

bool sub_0000000140119F30(Owner_140119F30* pOwner, int nKey);   // 0x0000000140119F30

// 0x0000000140CA5260
void sub_0000000140CA5260(void* pThis, sub_0000000140CA5260_Item* pItem)
{
    Owner_140119F30* pTarget = pItem->pTarget;
    if (pTarget && pItem->nType == 2 && pTarget->pData)
    {
        if (!sub_0000000140119F30(pTarget, pItem->GetId()))
            pItem->SetState(0);
    }
}
