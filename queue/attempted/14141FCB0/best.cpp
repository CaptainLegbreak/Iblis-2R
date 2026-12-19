// Serializes a lite message with three repeated string fields (1 to 3) and a repeated message field (4), then the
// unknown fields' raw bytes.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Child_14141FCB0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void SerializeWithCachedSizes(void* pOutput) const;   // slot 9
    virtual void Slot10();
    virtual int GetCachedSize() const;   // slot 11
};

template <class T> struct Repeated_14141FCB0
{
    T** pElements;             // 0x00
    int nSize;                 // 0x08
    int nCapacity;             // 0x0C
    void* pArena;              // 0x10
};

struct Message_14141FCB0
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x38 - 0x14];
    Repeated_14141FCB0<String_14074CA20> tField1;   // 0x38
    Repeated_14141FCB0<String_14074CA20> tField2;   // 0x50
    Repeated_14141FCB0<String_14074CA20> tField3;   // 0x68
    Repeated_14141FCB0<Child_14141FCB0> tField4;    // 0x80
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C5C0(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C5C0
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x000000014141FCB0
void sub_000000014141FCB0(Message_14141FCB0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->tField1.nSize; i++)
        sub_0000000140A7C5C0(1, pThis->tField1.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField2.nSize; i++)
        sub_0000000140A7C5C0(2, pThis->tField2.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField3.nSize; i++)
        sub_0000000140A7C5C0(3, pThis->tField3.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField4.nSize; i++)
    {
        const Child_14141FCB0* pChild = pThis->tField4.pElements[i];
        sub_0000000140A6BA30(pOutput, 0x22);
        sub_0000000140A6BA30(pOutput, pChild->GetCachedSize());
        pChild->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
