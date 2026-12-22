// Writes the message to the output stream: field 1 as a 64-bit varint and field 2 as a string when present, then any
// unknown fields.
struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt64_140714B00(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

struct UnknownNode_140714B00
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_140714B00
{
    UnknownNode_140714B00* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_140714B00
{
    void* pVtbl;
    UnknownRef_140714B00 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    unsigned long long nField1;            // 0x18
    unsigned long long nField2;            // 0x20
    const String_14074CA20* pField3;       // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: fields 1 and 2 as 64-bit varints and field 3 as a string when present, then any
// unknown fields.
// 0x0000000140714B00
void sub_0000000140714B00(Message_140714B00* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt64_140714B00(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_140714B00(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        sub_0000000140A7C730(3, pThis->pField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
