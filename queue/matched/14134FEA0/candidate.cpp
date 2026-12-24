// 0x000000014134FEA0: writes the optional submessage field 1 (the default instance's child when unset), then the unknown fields.

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct IMessage_14134FEA0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Serialize(void* pTarget);
    virtual void Slot10();
    virtual int GetCachedSize();
};

struct IProvider
{
    char aUnk000[0x8];
    void* pData;          // 0x08
    int nSize;            // 0x10
    char aUnk014[0x1C];
    unsigned char nFlags; // 0x30
    char aUnk031[0x7];
    IMessage_14134FEA0* pChild;  // 0x38
};
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141D21580

// 0x000000014134FEA0
void sub_000000014134FEA0(IProvider* pRecord, void* pTarget)
{
    if (pRecord->nFlags & 1)
    {
        IMessage_14134FEA0* pChild = pRecord->pChild ? pRecord->pChild : GameMatchmakeResponse_default_instance_->pChild;
        sub_00000001409F1D20(pTarget, 10);
        sub_00000001409F1D20(pTarget, pChild->GetCachedSize());
        pChild->Serialize(pTarget);
    }
    sub_00000001409F1B30(pTarget, pRecord->pData, pRecord->nSize);
}
