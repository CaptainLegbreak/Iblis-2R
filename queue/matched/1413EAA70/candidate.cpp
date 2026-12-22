struct IMessage_1413EAA70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SerializeWithCachedSizes(void* pOutput);
    virtual void Slot10();
    virtual int GetCachedSize();
};

struct String_14074CA20;

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413EAA70
{
    void* pVtbl;                 // 0x00
    void* pUnknownData;          // 0x08
    int nUnknownSize;            // 0x10
    unsigned char aPad14[0x1C];  // 0x14
    unsigned int nHasBits;       // 0x30
    unsigned int nPad34;         // 0x34
    IMessage_1413EAA70* pSub;    // 0x38
    const String_14074CA20* pField2;   // 0x40

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    void SerializeWithCachedSizes(void* pOutput);
};

extern Message_1413EAA70* CharacterTemplateRequest_default_instance_;   // 0x0000000141E107F0

// 0x00000001413EAA70
void Message_1413EAA70::SerializeWithCachedSizes(void* pOutput)
{
    if (HasBit(0))
    {
        IMessage_1413EAA70* pMessage = pSub ? pSub : CharacterTemplateRequest_default_instance_->pSub;
        sub_0000000140A6BA30(pOutput, 0x0A);
        sub_0000000140A6BA30(pOutput, pMessage->GetCachedSize());
        pMessage->SerializeWithCachedSizes(pOutput);
    }
    if (HasBit(1))
        sub_0000000140A7C730(2, pField2, pOutput);
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
