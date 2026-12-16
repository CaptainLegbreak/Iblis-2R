struct String_14074CA20;
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7C5C0(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C5C0

struct UnknownNode_1411B37C0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1411B37C0
{
    UnknownNode_1411B37C0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct RepeatedString_1411B37C0
{
    const String_14074CA20** ppElements;    // 0x00
    int nSize;                              // 0x08

    int size() const { return nSize; }
    const String_14074CA20* Get(int nIndex) const { return ppElements[nIndex]; }
};

struct Message_1411B37C0
{
    void* pVtbl;
    UnknownRef_1411B37C0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField1;       // 0x18
    RepeatedString_1411B37C0 tField2;      // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// Writes the message to the output stream: field 1 as a string when present, each entry of repeated field 2, then any
// unknown fields.
// 0x00000001411B37C0
void sub_00000001411B37C0(Message_1411B37C0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pField1, pOutput);
    for (int i = 0; i < pThis->tField2.size(); i++)
        sub_0000000140A7C5C0(2, pThis->tField2.Get(i), pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
