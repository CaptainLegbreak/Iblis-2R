// Serializes a lite message: optional message fields 1 and 2, then the unknown fields' raw bytes.
struct IMessage_1413319D0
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

struct Message_1413319D0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    IMessage_1413319D0* pFirst;          // 0x38
    IMessage_1413319D0* pSecond;         // 0x40

    static Message_1413319D0* default_instance_;   // 0x0000000141D21418
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// WireFormatLite::WriteMessage.
static inline void WriteMessage_1413319D0(int nTag, IMessage_1413319D0* pValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nTag);
    sub_00000001409F1D20(pOutput, pValue->GetCachedSize());
    pValue->SerializeWithCachedSizes(pOutput);
}

// 0x00000001413319D0
void sub_00000001413319D0(Message_1413319D0* pThis, void* pOutput)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
        WriteMessage_1413319D0(0x0A, pThis->pFirst ? pThis->pFirst : Message_1413319D0::default_instance_->pFirst, pOutput);
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        WriteMessage_1413319D0(0x12, pThis->pSecond ? pThis->pSecond : Message_1413319D0::default_instance_->pSecond, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
