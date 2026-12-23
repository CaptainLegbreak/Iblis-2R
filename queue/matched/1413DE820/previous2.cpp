// 0x00000001413DE820: writes the optional submessage field 1 (the default instance's child when unset), then the unknown fields.

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct IMessage_1413DE820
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
    IMessage_1413DE820* pChild;  // 0x38
};
extern IProvider* GameMatchmakeResponse_default_instance_;   // 0x0000000141E10708
// iblis: differs the default instance of this message, read for its child when the object has none

// 0x00000001413DE820
void sub_00000001413DE820(IProvider* pRecord, void* pTarget)
{
    if (pRecord->nFlags & 1)
    {
        IMessage_1413DE820* pChild = pRecord->pChild ? pRecord->pChild : GameMatchmakeResponse_default_instance_->pChild;
        sub_0000000140A6BA30(pTarget, 10);
        sub_0000000140A6BA30(pTarget, pChild->GetCachedSize());
        pChild->Serialize(pTarget);
    }
    sub_0000000140A6B840(pTarget, pRecord->pData, pRecord->nSize);
}
