// Writes the message to the output stream: field 1 as a varint and field 2 as a string when present, then any
// unknown fields.
struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt32_14073F190(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, static_cast<int>(nValue));
}

struct UnknownNode_14073F190
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_14073F190
{
    UnknownNode_14073F190* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_000000014073F190
{
    void* pVtbl;
    UnknownRef_14073F190 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField2;       // 0x18
    unsigned int nField1;                  // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x000000014073F190
void sub_000000014073F190(Message_000000014073F190* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt32_14073F190(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pField2, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
