// Writes the message to the output stream: field 1 as a 64-bit varint and field 2 as a string when present, then any
// unknown fields.
struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt64_1411B1F80(int nField, unsigned long long nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BC10(pOutput, nValue);
}

struct UnknownNode_1411B1F80
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1411B1F80
{
    UnknownNode_1411B1F80* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_1411B1F80
{
    void* pVtbl;
    UnknownRef_1411B1F80 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField1;       // 0x18
    unsigned long long nField2;            // 0x20
    unsigned long long nField3;            // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: field 1 as a string and fields 2 and 3 as 64-bit varints when present, then any
// unknown fields.
// 0x00000001411B1F80
void sub_00000001411B1F80(Message_1411B1F80* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_1411B1F80(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt64_1411B1F80(3, pThis->nField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
