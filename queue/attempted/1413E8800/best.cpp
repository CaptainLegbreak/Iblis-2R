struct IMessage_1413E8800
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
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413E8800
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    IMessage_1413E8800** ppItems;           // 0x38 (repeated message, field 2)
    int nItems;                             // 0x40
    unsigned char aPad44[0x0C];             // 0x44
    unsigned int nField1;                   // 0x50

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: optional uint32 (field 1), repeated message (field 2), then the unknown-field bytes.
// 0x00000001413E8800
void Message_1413E8800::SerializeWithCachedSizes(void* pOutput)
{
    if (nHasBits & 1)
    {
        unsigned int nValue = nField1;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    for (int i = 0; i < nItems; i++)
    {
        IMessage_1413E8800* pItem = ppItems[i];
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pItem->GetCachedSize());
        pItem->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
