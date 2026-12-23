struct IMessage_14140C090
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

void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

inline void WriteUInt64_14140C090(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

inline void WriteUInt32_14140C090(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct IProvider
{
    void* pVtbl;                 // 0x00
    void* pUnknownData;          // 0x08
    int nUnknownSize;            // 0x10
    unsigned char aPad14[0x1C];  // 0x14
    unsigned int nHasBits;       // 0x30
    unsigned int nPad34;         // 0x34
    unsigned long long nField1;  // 0x38
    IMessage_14140C090* pSub;    // 0x40
    unsigned int nField3;        // 0x48

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    void SerializeWithCachedSizes(void* pOutput);
};

extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141E108A8
// iblis: differs default instance pointer; field read needs this message type

// Writes field 1 as a 64-bit varint, field 2 as a nested message and field 3 as a 32-bit varint when present, then
// the unknown fields.
// 0x000000014140C090
void IProvider::SerializeWithCachedSizes(void* pOutput)
{
    if (HasBit(0))
        WriteUInt64_14140C090(1, nField1, pOutput);
    if (HasBit(1))
    {
        IMessage_14140C090* pMessage = pSub ? pSub : NewInviteRequest_default_instance_->pSub;
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pMessage->GetCachedSize());
        pMessage->SerializeWithCachedSizes(pOutput);
    }
    if (HasBit(2))
        WriteUInt32_14140C090(3, nField3, pOutput);
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
