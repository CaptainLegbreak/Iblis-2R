// Writes the message to the output stream: field 1 as a string and field 2 as a varint when present, then any
// unknown fields.
struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

inline void WriteUInt32_141106390(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, static_cast<int>(nValue));
}

struct UnknownNode_141106390
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_141106390
{
    UnknownNode_141106390* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_0000000141106390
{
    void* pVtbl;
    UnknownRef_141106390 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_1406DCD20* pField1;       // 0x18
    unsigned int nField2;                  // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x0000000141106390
void sub_0000000141106390(Message_0000000141106390* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_141106390(2, pThis->nField2, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
