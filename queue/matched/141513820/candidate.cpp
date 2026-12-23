struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct SubMessage_141513820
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
    virtual void SerializeWithCachedSizes(void* pOutput) const;
    virtual void Slot10();
    virtual int GetCachedSize() const;
};

inline void WriteMessage_141513820(int nField, const SubMessage_141513820& tValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    sub_0000000140A6BA30(pOutput, tValue.GetCachedSize());
    tValue.SerializeWithCachedSizes(pOutput);
}

struct Deletable_00000001415115F0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_14074CA20* pField1;        // 0x38
    const String_14074CA20* pField2;        // 0x40
    SubMessage_141513820* pField3;          // 0x48

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Deletable_00000001415115F0* Context_ProgramInfo_SdkInfo_default_instance_;   // 0x0000000141E11310
// iblis: differs read here as this message type to reach its default field 3

// SerializeWithCachedSizes (lite): fields 1 and 2 (strings), field 3 (message, the default instance's when unset),
// then the unknown-field bytes.
// 0x0000000141513820
void sub_0000000141513820(Deletable_00000001415115F0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pField2, pOutput);
    if (pThis->HasBit(2))
        WriteMessage_141513820(3, pThis->pField3 != nullptr ? *pThis->pField3 : *Context_ProgramInfo_SdkInfo_default_instance_->pField3, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
