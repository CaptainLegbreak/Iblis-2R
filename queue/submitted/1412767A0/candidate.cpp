// Writes the message to the output stream: field 1 and field 2 when present, then any unknown fields.
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490
void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30

struct UnknownNode_1412767A0
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_1412767A0
{
    UnknownNode_1412767A0* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_00000001412767A0
{
    void* pVtbl;
    UnknownRef_1412767A0 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    char unk0x14[0x04];
    int nField1;                           // 0x18
    unsigned int nField2;                  // 0x1C

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x00000001412767A0
void sub_00000001412767A0(Message_00000001412767A0* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C490(1, pThis->nField1, pOutput);
    if (pThis->HasBit(1))
    {
        const unsigned int nValue = pThis->nField2;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
