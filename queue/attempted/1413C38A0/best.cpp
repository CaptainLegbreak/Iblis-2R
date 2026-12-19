struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct IMessage_1413C38A0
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

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413C38A0
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    unsigned char aPad14[0x1C];          // 0x14
    unsigned int nHasBits;               // 0x30
    unsigned int nPad34;                 // 0x34
    String_14074CA20* pName;             // 0x38
    IMessage_1413C38A0** ppItems;        // 0x40
    int nItems;                          // 0x48

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }
};

// Writes field 1 (string) when present and each entry of field 2 (messages), then the unknown fields' raw bytes.
// 0x00000001413C38A0
void sub_00000001413C38A0(Message_1413C38A0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    for (int i = 0; i < pThis->nItems; ++i)
    {
        IMessage_1413C38A0* pMessage = pThis->ppItems[i];
        sub_0000000140A6BA30(pOutput, 0x12);
        sub_0000000140A6BA30(pOutput, pMessage->GetCachedSize());
        pMessage->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
