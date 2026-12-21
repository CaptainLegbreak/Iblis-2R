struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct SubMessage_141427840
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

inline void WriteUInt32_141427840(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

inline void WriteMessage_141427840(int nField, const SubMessage_141427840& tValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    sub_0000000140A6BA30(pOutput, tValue.GetCachedSize());
    tValue.SerializeWithCachedSizes(pOutput);
}

struct Message_141427840
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    const String_14074CA20* pField1;        // 0x38
    SubMessage_141427840** ppField3;        // 0x40, repeated
    int nField3Count;                       // 0x48
    int nField3Capacity;                    // 0x4C
    void* pField3Arena;                     // 0x50
    unsigned int nField2;                   // 0x58

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): field 1 (string) and field 2 (32-bit varint) when present, every field 3
// (repeated message), then the unknown-field bytes.
// 0x0000000141427840
void sub_0000000141427840(Message_141427840* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_141427840(2, pThis->nField2, pOutput);
    for (int i = 0; i < pThis->nField3Count; ++i)
        WriteMessage_141427840(3, *pThis->ppField3[i], pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
