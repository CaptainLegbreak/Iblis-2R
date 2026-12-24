// Writes the message to the output stream: fields 1 and 2 as strings and fields 3 and 4 as 32-bit varints when
// present, then any unknown fields.
struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

inline void WriteUInt32_1406C8B10(int nField, unsigned int nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1D20(pOutput, nValue);
}

struct UnknownNode_1406BDAE0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1406BDAE0
{
    UnknownNode_1406BDAE0* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_00000001406C8B10
{
    void* pVtbl;
    UnknownRef_1406BDAE0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_1406DCD20* pField1;       // 0x18
    const String_1406DCD20* pField2;       // 0x20
    unsigned int nField3;                  // 0x28
    unsigned int nField4;                  // 0x2C

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x00000001406C8B10
void sub_00000001406C8B10(Message_00000001406C8B10* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A02A20(2, pThis->pField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt32_1406C8B10(3, pThis->nField3, pOutput);
    if (pThis->HasBit(3))
        WriteUInt32_1406C8B10(4, pThis->nField4, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
