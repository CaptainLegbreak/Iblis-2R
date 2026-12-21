// Serializes a lite message: repeated string field 1, repeated message field 2, then the unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct IMessage_1413C22A0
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

struct Message_1413C22A0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x38 - 0x14];
    String_14074CA20** ppNames;          // 0x38
    int nNames;                          // 0x40
    char unk0x44[0x50 - 0x44];
    IMessage_1413C22A0** ppItems;        // 0x50
    int nItems;                          // 0x58
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C5C0(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C5C0
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// WireFormatLite::WriteMessage.
static inline void WriteMessage_1413C22A0(int nTag, IMessage_1413C22A0* pValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nTag);
    sub_0000000140A6BA30(pOutput, pValue->GetCachedSize());
    pValue->SerializeWithCachedSizes(pOutput);
}

// 0x00000001413C22A0
void sub_00000001413C22A0(Message_1413C22A0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nNames; ++i)
        sub_0000000140A7C5C0(1, pThis->ppNames[i], pOutput);
    for (int i = 0; i < pThis->nItems; ++i)
        WriteMessage_1413C22A0(0x12, pThis->ppItems[i], pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
