// Writes the message to the output stream: field 1 as a string and field 2 as a varint when present, then any
// unknown fields.
struct String_14074CA20;
void sub_0000000140A6BA30(void* pOutput, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

inline void WriteUInt32_14118A8B0(int nField, unsigned int nValue, void* pOutput)
{
    sub_0000000140A6BA30(pOutput, nField << 3);
    sub_0000000140A6BA30(pOutput, static_cast<int>(nValue));
}

struct UnknownNode_14118A8B0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_14118A8B0
{
    UnknownNode_14118A8B0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_000000014118A8B0
{
    void* pVtbl;
    UnknownRef_14118A8B0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField1;       // 0x18
    unsigned int nField2;                  // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x000000014118A8B0
void sub_000000014118A8B0(Message_000000014118A8B0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    if (pThis->HasBit(1))
        WriteUInt32_14118A8B0(2, pThis->nField2, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
