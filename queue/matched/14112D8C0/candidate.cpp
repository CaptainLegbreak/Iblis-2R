// Writes the message to the output stream: field 1 as a 64-bit varint and field 2 as a string when present, then any
// unknown fields.
struct String_1406DCD20;
void sub_00000001409F1D20(void* pOutput, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20

inline void WriteUInt64_14112D8C0(int nField, unsigned long long nValue, void* pOutput)
{
    sub_00000001409F1D20(pOutput, nField << 3);
    sub_00000001409F1F00(pOutput, nValue);
}

struct UnknownNode_14112D8C0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_14112D8C0
{
    UnknownNode_14112D8C0* pNode;
    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_14112D8C0
{
    void* pVtbl;
    UnknownRef_14112D8C0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_1406DCD20* pField1;       // 0x18
    unsigned long long nField2;            // 0x20
    unsigned long long nField3;            // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// SerializeWithCachedSizes: field 1 as a string and fields 2 and 3 as 64-bit varints when present, then any
// unknown fields.
// 0x000000014112D8C0
void sub_000000014112D8C0(Message_14112D8C0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A02A20(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt64_14112D8C0(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2))
        WriteUInt64_14112D8C0(3, pThis->nField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
