// Writes the message to the output stream: field 2 and field 3 when present, then any unknown fields.
struct String_14074CA20;
void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730

struct UnknownNode_14119D880
{
    void* p0;
    void* pData;   // 0x08
};

struct UnknownRef_14119D880
{
    UnknownNode_14119D880* pNode;
    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_000000014119D880
{
    void* pVtbl;
    UnknownRef_14119D880 tUnknown;         // 0x08
    unsigned int nHasBits;                 // 0x10
    const String_14074CA20* pField3;       // 0x18
    int nField2;                           // 0x20

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x000000014119D880
void sub_000000014119D880(Message_000000014119D880* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C490(2, pThis->nField2, pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(3, pThis->pField3, pOutput);
    if (pThis->tUnknown.pNode && pThis->tUnknown.pNode->pData)
        pThis->tUnknown.Forward(pOutput);
}
