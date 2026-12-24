struct IMessage_14137D270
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

void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pOutput, void* pData, int nSize);   // 0x00000001409F1B30

inline void WriteUInt64_14137D270(int nField, unsigned long long nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1F00(pOutput, nValue);
}

inline void WriteUInt32_14137D270(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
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
    IMessage_14137D270* pSub;    // 0x40
    unsigned int nField3;        // 0x48

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    void SerializeWithCachedSizes(void* pOutput);
};

extern IProvider* NewInviteRequest_default_instance_;   // 0x0000000141D21698

// Writes field 1 as a 64-bit varint, field 2 as a nested message and field 3 as a 32-bit varint when present, then
// the unknown fields.
// 0x000000014137D270
void IProvider::SerializeWithCachedSizes(void* pOutput)
{
    if (HasBit(0))
        WriteUInt64_14137D270(1, nField1, pOutput);
    if (HasBit(1))
    {
        IMessage_14137D270* pMessage = pSub ? pSub : NewInviteRequest_default_instance_->pSub;
        sub_00000001409F1D20(pOutput, 0x12);
        sub_00000001409F1D20(pOutput, pMessage->GetCachedSize());
        pMessage->SerializeWithCachedSizes(pOutput);
    }
    if (HasBit(2))
        WriteUInt32_14137D270(3, nField3, pOutput);
    sub_00000001409F1B30(pOutput, pUnknownData, nUnknownSize);
}
