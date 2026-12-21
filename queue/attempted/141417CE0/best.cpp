struct IMessage_141417CE0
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

struct Message_141417CE0
{
    void* pVtbl;                        // 0x00
    void* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    unsigned char aPad14[0x1C];         // 0x14
    unsigned int nHasBits;              // 0x30
    unsigned int nPad34;                // 0x34
    IMessage_141417CE0** ppItems;       // 0x38 (repeated message field 1)
    int nItemCount;                     // 0x40
    int nPad44;                         // 0x44
    void* pPad48;                       // 0x48
    void* pField2;                      // 0x50

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }
};

// SerializeWithCachedSizes (lite): every element of repeated field 1, field 2 (string) when present, then the
// unknown-field bytes.
// 0x0000000141417CE0
void sub_0000000141417CE0(Message_141417CE0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nItemCount; i++)
    {
        IMessage_141417CE0* pItem = pThis->ppItems[i];
        sub_0000000140A6BA30(pOutput, 10);
        sub_0000000140A6BA30(pOutput, pItem->GetCachedSize());
        pItem->SerializeWithCachedSizes(pOutput);
    }
    if (pThis->HasBit(1))
        sub_0000000140A7CA10(2, pThis->pField2, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
