void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct IMessage_0000000141408C50
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void SerializeWithCachedSizes(void* pOutput);   // 0x48
    virtual void Slot50();
    virtual int GetCachedSize();                            // 0x58
};

inline void WriteMessage_0000000141408C50(int nField, IMessage_0000000141408C50* pValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    sub_0000000140A6BA30(pOutput, pValue->GetCachedSize());
    pValue->SerializeWithCachedSizes(pOutput);
}

inline void WriteUInt32_0000000141408C50(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct Message_0000000141408C50
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    IMessage_0000000141408C50** ppItems;    // 0x38
    int nItems;                             // 0x40
    char pad44[0x0C];
    unsigned int nField2;                   // 0x50

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): every item of repeated message field 1, field 2 as a 32-bit varint when present,
// then the unknown-field bytes.
// 0x0000000141408C50
void sub_0000000141408C50(Message_0000000141408C50* pThis, void* pOutput)
{
    for (int i = 0, n = pThis->nItems; i < n; i++)
        WriteMessage_0000000141408C50(1, pThis->ppItems[i], pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_0000000141408C50(2, pThis->nField2, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
