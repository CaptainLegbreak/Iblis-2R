struct SlotTable_140911B30;

void sub_0000000140911B30(SlotTable_140911B30* pThis, unsigned int nSlot, int nOwner, int nKey, bool bHeld, bool bRelease);   // 0x0000000140911B30

struct Slice_140911CF0
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// iblis: differs called as a member returning the slice by value (same calling convention as the tree's out-pointer form)
struct Table_140911CF0
{
    Slice_140911CF0 sub_0000000140911CF0(unsigned int nIndex);   // 0x0000000140911CF0
};

struct KeyEntry_1409113F0
{
    char unk0x00[0x14];
    int nKey;                               // 0x14
};

struct KeyBase_1409113F0
{
    char unk0x00[0x28];
    KeyEntry_1409113F0* pEntries;           // 0x28
    unsigned int nEntries;                  // 0x30
};

struct KeyTable_1409113F0
{
    KeyBase_1409113F0* pBase;               // 0x00
};

struct Named_1409113F0
{
    char unk0x00[0x28];
    char tName[1];                          // 0x28
};

struct Holder_1409113F0
{
    char unk0x00[0x18];
    Named_1409113F0* pNamed;                // 0x18
};

struct Owner_1409113F0
{
    char unk0x00[0x98];
    Holder_1409113F0* pHolder;              // 0x98
    char unk0xA0[8];
    KeyTable_1409113F0* pTable;             // 0xA8
};

struct Checker_1409113F0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual bool Check(const void* pName);
};

struct Context_1409113F0
{
    char unk0x00[0x18];
    Checker_1409113F0*** pppChecker;        // 0x18
    char unk0x20[0xA0];
    char tSlots[1];                         // 0xC0
};

extern void* g_00000001418BE870;   // 0x00000001418BE870
extern int g_0000000141D642E0;   // 0x0000000141D642E0
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern char g_0000000141EA7150[];   // 0x0000000141EA7150

static inline unsigned int FindKey_1409113F0(KeyTable_1409113F0* pTable, int nKey)
{
    if (nKey)
    {
        KeyBase_1409113F0* pBase = pTable->pBase;
        for (unsigned int i = 0; i < pBase->nEntries; ++i)
        {
            if (nKey == pBase->pEntries[i].nKey)
                return i;
        }
    }
    return g_0000000141C48F60;
}

// Binds each listed element's slot in the context's slot table, with the key read from the owner's table and the
// held flag from the context's checker for the owner's name.
// 0x00000001409113F0
void sub_00000001409113F0(void* pUnused, Slice_140911CF0* pElems, Slice_140911CF0* pFlags, Owner_1409113F0* pOwner)
{
    Context_1409113F0* pContext = (Context_1409113F0*)g_00000001418BE870;
    SlotTable_140911B30* pSlots = (SlotTable_140911B30*)pContext->tSlots;
    KeyTable_1409113F0* pTable = pOwner->pTable;
    Slice_140911CF0 tKeys = ((Table_140911CF0*)pTable)->sub_0000000140911CF0(FindKey_1409113F0(pTable, g_0000000141D642E0));
    Named_1409113F0* pNamed = pOwner->pHolder->pNamed;
    const void* pName = pNamed ? (const void*)pNamed->tName : (const void*)g_0000000141EA7150;
    bool bHeld = (**pContext->pppChecker)->Check(pName);
    unsigned int i = 0;
    if (i < pElems->nCount)
    {
        unsigned int nKeyStride = tKeys.nStride;
        char* pKeyData = tKeys.pData;
        do
        {
            const int* pElem = (const int*)(pElems->pData + i * pElems->nStride);
            sub_0000000140911B30(pSlots, pElem[1], pElem[0], *(const int*)(pKeyData + i * nKeyStride), bHeld, *(const bool*)(pFlags->pData + i * pFlags->nStride));
        } while (++i < pElems->nCount);
    }
}
