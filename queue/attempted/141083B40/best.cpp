extern unsigned int g_0000000141EBB228;   // 0x0000000141EBB228
extern unsigned int g_0000000141EBB22C;   // 0x0000000141EBB22C

struct Binding_141083B40
{
    void* pData;                            // 0x00
    unsigned int n08;                       // 0x08
    unsigned int nKey;                      // 0x0C (unused here)
    unsigned int nA;                        // 0x10 .. read below through the source record
};

struct Source_141083B40
{
    unsigned int n00;                       // 0x00
    unsigned int n04;                       // 0x04
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    char aData[1];                          // 0x10
};

struct SlotEntry_141083B40
{
    char* pData;                            // 0x00
    unsigned int nA;                        // 0x08
    unsigned int nB;                        // 0x0C
    unsigned int nC;                        // 0x10
    char unk0x14[0x18 - 0x14];
};

struct Table_141083B40
{
    unsigned int nSlots;                    // 0x00
    unsigned int nUsed;                     // 0x04
    char unk0x08[0x10 - 0x08];
    SlotEntry_141083B40 aSlots[1];          // 0x10
};

struct Record_141083B40
{
    bool bActive;                           // 0x00
    char unk0x01[0x04 - 0x01];
    unsigned int nKind;                     // 0x04
    char unk0x08[0x0C - 0x08];
    unsigned int nKey;                      // 0x0C
    void* pTarget;                          // 0x10
};

struct Info_141083B40
{
    char unk0x00[0x68];
    unsigned int nCount;                    // 0x68
};

struct Program_141083B40
{
    char unk0x00[0x10];
    void* p10;                              // 0x10
    char unk0x18[0x38 - 0x18];
    Info_141083B40* pInfo;                  // 0x38
};

struct Context_141083B40
{
    char unk0x00[0x10];
    Record_141083B40* pRecords;             // 0x10
    unsigned int nRecords;                  // 0x18
    char unk0x1C[0x98 - 0x1C];
    Program_141083B40* pProgram;            // 0x98
};

__forceinline Record_141083B40* FindRecord_141083B40(Context_141083B40* pContext, unsigned int nKind, unsigned int nKey)
{
    for (unsigned int i = 0; i < pContext->nRecords; ++i)
    {
        Record_141083B40* pRecord = &pContext->pRecords[i];
        if (pRecord->bActive && nKind == pRecord->nKind && pRecord->nKey == nKey)
            return pRecord;
    }
    return nullptr;
}

// Copies the first key into the destination, then binds the record of the second key into slot nSlot of the first
// key's table: the slot gets the record's data pointer and its three counts.
// 0x0000000141083B40
void sub_0000000141083B40(unsigned int** ppDst, unsigned int nIndex, unsigned int** ppSrc, unsigned int nSlot,
                          unsigned int** ppKey, Context_141083B40* pContext)
{
    Program_141083B40* pProgram = pContext->pProgram;
    if (!pProgram || !pProgram->p10 || nIndex >= pProgram->pInfo->nCount)
        return;
    if (*ppDst != *ppSrc)
        **ppDst = **ppSrc;
    unsigned int nFirst = **ppSrc;
    unsigned int nSecond = **ppKey;
    Record_141083B40* pFirst = FindRecord_141083B40(pContext, g_0000000141EBB228, nFirst);
    if (!pFirst)
        return;
    Table_141083B40* pTable = static_cast<Table_141083B40*>(pFirst->pTarget);
    if (!pTable->nUsed)
        return;
    Record_141083B40* pSecond = FindRecord_141083B40(pContext, g_0000000141EBB22C, nSecond);
    if (!pSecond)
        return;
    Source_141083B40* pSource = static_cast<Source_141083B40*>(pSecond->pTarget);
    if (nSlot >= pTable->nSlots)
        return;
    SlotEntry_141083B40& rSlot = pTable->aSlots[nSlot];
    rSlot.nA = pSource->n00;
    rSlot.pData = pSource->aData;
    rSlot.nB = pSource->n04;
    rSlot.nC = pSource->n08;
}
