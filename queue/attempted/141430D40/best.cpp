struct String_14074CA20;

struct IMessage_141430D40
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
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct Message_141430D40
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    unsigned char aPad14[0x1C];             // 0x14
    unsigned int nHasBits;                  // 0x30
    unsigned int nPad34;                    // 0x34
    String_14074CA20* pField1;              // 0x38
    String_14074CA20* pField2;              // 0x40
    IMessage_141430D40** ppItems;           // 0x48 (repeated message, field 3)
    int nItems;                             // 0x50

    void SerializeWithCachedSizes(void* pOutput);
};

// Lite message: optional strings (fields 1 and 2), repeated message (field 3), then the unknown-field bytes.
// 0x0000000141430D40
void Message_141430D40::SerializeWithCachedSizes(void* pOutput)
{
    if (*(unsigned char*)&nHasBits & 1)
        sub_0000000140A7C730(1, pField1, pOutput);
    if ((unsigned char)(nHasBits >> 1) & 1)
        sub_0000000140A7C730(2, pField2, pOutput);
    for (int i = 0; i < nItems; i++)
    {
        IMessage_141430D40* pItem = ppItems[i];
        sub_0000000140A6BA30(pOutput, 0x1A);
        sub_0000000140A6BA30(pOutput, pItem->GetCachedSize());
        pItem->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pUnknownData, nUnknownSize);
}
