void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10

struct IMessage_00000001413BC0D0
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

inline void WriteMessage_00000001413BC0D0(int nField, IMessage_00000001413BC0D0* pValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, (nField << 3) | 2);
    sub_0000000140A6BA30(pOutput, pValue->GetCachedSize());
    pValue->SerializeWithCachedSizes(pOutput);
}

inline void WriteUInt64_00000001413BC0D0(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

struct Message_00000001413BC0D0
{
    void* pVtbl;                            // 0x00
    void* pUnknownData;                     // 0x08
    int nUnknownSize;                       // 0x10
    char pad14[0x1C];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    IMessage_00000001413BC0D0** ppItems;    // 0x38
    int nItems;                             // 0x40
    char pad44[0x0C];
    unsigned long long nField2;             // 0x50

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes (lite): every item of repeated message field 1, field 2 as a 32-bit varint when present,
// then the unknown-field bytes.
// 0x00000001413BC0D0
void sub_00000001413BC0D0(Message_00000001413BC0D0* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nItems; i++)
        WriteMessage_00000001413BC0D0(1, pThis->ppItems[i], pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_00000001413BC0D0(2, pThis->nField2, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
