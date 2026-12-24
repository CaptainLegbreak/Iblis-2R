struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

inline void WriteUInt32_1412243F0(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
}

struct UnknownNode_1412243F0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1412243F0
{
    UnknownNode_1412243F0* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_1412243F0
{
    void* pVtbl;
    UnknownRef_1412243F0 tUnknown;          // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    const String_1406DCD20* pField1;        // 0x18
    unsigned int nField2;                   // 0x20
    unsigned int nField3;                   // 0x24

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: field 1 as a string, fields 2 and 3 as 32-bit varints, when present, then any
// unknown fields.
// 0x00000001412243F0
void sub_00000001412243F0(Message_1412243F0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_1412243F0(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt32_1412243F0(3, pThis->nField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
