void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Element_1413C6BF0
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

struct Message_1413C6BF0
{
    char pad00[0x08];
    void* pUnknownFields;                   // 0x08
    int nUnknownFieldsSize;                 // 0x10
    char pad14[0x38 - 0x14];
    Element_1413C6BF0** ppElements;         // 0x38
    int nCount;                             // 0x40
};

// Writes each element of repeated message field 5 (tag, cached length, body), then the unknown fields.
// 0x00000001413C6BF0
void sub_00000001413C6BF0(Message_1413C6BF0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nCount; ++i)
    {
        Element_1413C6BF0* pElement = pThis->ppElements[i];
        sub_0000000140A6BA30(pOutput, 42);
        sub_0000000140A6BA30(pOutput, pElement->GetCachedSize());
        pElement->SerializeWithCachedSizes(pOutput);
    }
    sub_0000000140A6B840(pOutput, pThis->pUnknownFields, pThis->nUnknownFieldsSize);
}
