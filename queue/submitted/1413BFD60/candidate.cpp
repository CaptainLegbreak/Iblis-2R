// Serializes a lite message: optional message fields 1 and 2, then the unknown fields' raw bytes.
struct IMessage_1413BFD60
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

struct Message_1413BFD60
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    IMessage_1413BFD60* pFirst;          // 0x38
    IMessage_1413BFD60* pSecond;         // 0x40

    static Message_1413BFD60* default_instance_;   // 0x0000000141E10618
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// WireFormatLite::WriteMessage.
static inline void WriteMessage_1413BFD60(int nTag, IMessage_1413BFD60* pValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nTag);
    sub_0000000140A6BA30(pOutput, pValue->GetCachedSize());
    pValue->SerializeWithCachedSizes(pOutput);
}

// 0x00000001413BFD60
void sub_00000001413BFD60(Message_1413BFD60* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessage_1413BFD60(0x0A, pThis->pFirst ? pThis->pFirst : Message_1413BFD60::default_instance_->pFirst, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        WriteMessage_1413BFD60(0x12, pThis->pSecond ? pThis->pSecond : Message_1413BFD60::default_instance_->pSecond, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
