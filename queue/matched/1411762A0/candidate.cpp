void sub_0000000140A6BA30(void*,int); // 0x0000000140A6BA30
// Writes the message to the output stream: field 1 and field 2 (both 32-bit) when present, then any unknown fields.
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490

struct UnknownNode_1411762A0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1411762A0
{
    UnknownNode_1411762A0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_00000001411762A0
{
    void* pVtbl;
    UnknownRef_1411762A0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    char pad14[0x18 - 0x14];
    int nField1;                           // 0x18
    int nField2;                           // 0x1C
    int nField3;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x00000001411762A0
void sub_00000001411762A0(Message_00000001411762A0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C490(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C490(2, pThis->nField2, pOutput);
    if (pThis->HasBit(2)) { int value=pThis->nField3;sub_0000000140A6BA30(pOutput,24);sub_0000000140A6BA30(pOutput,value); }
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
