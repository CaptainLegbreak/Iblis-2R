// Writes the message to the output stream: fields 1 and 2 as strings and fields 3 and 4 as 32-bit varints when
// present, then any unknown fields.
struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt32_140738810(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct UnknownNode_14072D7E0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_14072D7E0
{
    UnknownNode_14072D7E0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_0000000140738810
{
    void* pVtbl;
    UnknownRef_14072D7E0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField1;       // 0x18
    const String_14074CA20* pField2;       // 0x20
    unsigned int nField3;                  // 0x28
    unsigned int nField4;                  // 0x2C

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x0000000140738810
void sub_0000000140738810(Message_0000000140738810* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(2, pThis->pField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt32_140738810(3, pThis->nField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt32_140738810(4, pThis->nField4, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
