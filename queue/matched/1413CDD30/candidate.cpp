struct IMessage_1413CDD30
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

void sub_0000000140A7CA10(int nField, const void* pValue, void* pOutput);   // 0x0000000140A7CA10
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

struct IProvider
{
    void* pVtbl;                 // 0x00
    void* pUnknownData;          // 0x08
    int nUnknownSize;            // 0x10
    unsigned char aPad14[0x1C];  // 0x14
    unsigned int nHasBits;       // 0x30
    unsigned int nPad34;         // 0x34
    void* pField1;               // 0x38
    IMessage_1413CDD30* pSub;    // 0x40

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    void SerializeWithCachedSizes(void* pOutput);
};

extern IProvider* SessionUpdateRequest_default_instance_;   // 0x0000000141E10678
// iblis: differs default instance pointer; field read needs this message type

// 0x00000001413CDD30
void IProvider::SerializeWithCachedSizes(void* pOutput)
{
    if (HasBit(0))
        sub_0000000140A7CA10(1, pField1, pOutput);
    if (HasBit(1))
    {
        IMessage_1413CDD30* pMessage = pSub ? pSub : SessionUpdateRequest_default_instance_->pSub;
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pMessage->GetCachedSize());
        pMessage->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
