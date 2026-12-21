struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt32_1412A8F40(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, nValue);
}

struct UnknownNode_1412A8F40
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1412A8F40
{
    UnknownNode_1412A8F40* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_1412A8F40
{
    void* pVtbl;
    UnknownRef_1412A8F40 tUnknown;          // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    const String_14074CA20* pField1;        // 0x18
    unsigned int nField2;                   // 0x20
    unsigned int nField3;                   // 0x24

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: field 1 as a string, fields 2 and 3 as 32-bit varints, when present, then any
// unknown fields.
// 0x00000001412A8F40
void sub_00000001412A8F40(Message_1412A8F40* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_1412A8F40(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt32_1412A8F40(3, pThis->nField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
