struct IMessage_14140D270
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

struct Message_14140D270
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    unsigned long long nField1;             // 0x38
    IMessage_14140D270** ppItems;           // 0x40 (repeated message, field 2)
    int nItems;                             // 0x48

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: optional uint64 (field 1), repeated message (field 2), then the unknown-field bytes.
// 0x000000014140D270
void Message_14140D270::SerializeWithCachedSizes(void* pOutput)
{
    if (nHasBits & 1)
    {
        unsigned long long nValue = nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    for (int i = 0; i < nItems; i++)
    {
        IMessage_14140D270* pItem = ppItems[i];
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pItem->GetCachedSize());
        pItem->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
