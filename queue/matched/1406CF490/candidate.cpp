// Writes the message to the output stream: field 1 as a varint and field 2 as a string when present, then any
// unknown fields.
struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

inline void WriteUInt32_1406CF490(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, static_cast<int>(nValue));
}

struct UnknownNode_1406CF490
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1406CF490
{
    UnknownNode_1406CF490* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_00000001406CF490
{
    void* pVtbl;
    UnknownRef_1406CF490 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_1406DCD20* pField2;       // 0x18
    unsigned int nField1;                  // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x00000001406CF490
void sub_00000001406CF490(Message_00000001406CF490* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        WriteUInt32_1406CF490(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A02A20(2, pThis->pField2, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
