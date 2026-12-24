// Serializes a lite message with three repeated string fields (1 to 3) and a repeated message field (4), then the
// unknown fields' raw bytes.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Child_141390E90
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual void SerializeWithCachedSizes(void* pOutput) const;   // slot 9
    virtual void Slot10();
    virtual int GetCachedSize() const;   // slot 11
};

template <class T> struct Repeated_141390E90
{
    T** pElements;             // 0x00
    int nSize;                 // 0x08
    int nCapacity;             // 0x0C
    void* pArena;              // 0x10
};

struct Message_141390E90
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x38 - 0x14];
    Repeated_141390E90<String_1406DCD20> tField1;   // 0x38
    Repeated_141390E90<String_1406DCD20> tField2;   // 0x50
    Repeated_141390E90<String_1406DCD20> tField3;   // 0x68
    Repeated_141390E90<Child_141390E90> tField4;    // 0x80
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_0000000140A028B0(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A028B0
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x0000000141390E90
void sub_0000000141390E90(Message_141390E90* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->tField1.nSize; i++)
        sub_0000000140A028B0(1, pThis->tField1.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField2.nSize; i++)
        sub_0000000140A028B0(2, pThis->tField2.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField3.nSize; i++)
        sub_0000000140A028B0(3, pThis->tField3.pElements[i], pOutput);
    for (int i = 0; i < pThis->tField4.nSize; i++)
    {
        const Child_141390E90* pChild = pThis->tField4.pElements[i];
        sub_00000001409F1D20(pOutput, 0x22);
        sub_00000001409F1D20(pOutput, pChild->GetCachedSize());
        pChild->SerializeWithCachedSizes(pOutput);
    }
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
