struct SlotTable_1409846D0;

void sub_00000001409846D0(SlotTable_1409846D0* pThis, unsigned int nSlot, int nOwner, int nKey, bool bHeld, bool bRelease);   // 0x00000001409846D0

struct Slice_140984890
{
    char* pData;
    unsigned int nCount;
    unsigned int nStride;
};

// iblis: differs called as a member returning the slice by value (same calling convention as the tree's out-pointer form)
struct Table_140984890
{
    Slice_140984890 sub_0000000140984890(unsigned int nIndex);   // 0x0000000140984890
};

struct KeyEntry_140983F90
{
    char unk0x00[0x14];
    int nKey;                               // 0x14
};

struct KeyBase_140983F90
{
    char unk0x00[0x28];
    KeyEntry_140983F90* pEntries;           // 0x28
    unsigned int nEntries;                  // 0x30
};

struct KeyTable_140983F90
{
    KeyBase_140983F90* pBase;               // 0x00
};

struct Named_140983F90
{
    char unk0x00[0x28];
    char tName[1];                          // 0x28
};

struct Holder_140983F90
{
    char unk0x00[0x18];
    Named_140983F90* pNamed;                // 0x18
};

struct Owner_140983F90
{
    char unk0x00[0x98];
    Holder_140983F90* pHolder;              // 0x98
    char unk0xA0[8];
    KeyTable_140983F90* pTable;             // 0xA8
};

struct Checker_140983F90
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

struct Context_140983F90
{
    char unk0x00[0x18];
    Checker_140983F90*** pppChecker;        // 0x18
    char unk0x20[0xA0];
    char tSlots[1];                         // 0xC0
};

extern void* g_00000001419ADDE0;   // 0x00000001419ADDE0
extern int g_0000000141E53590;   // 0x0000000141E53590
extern int g_0000000141D38140;   // 0x0000000141D38140
extern char g_0000000141F96560[];   // 0x0000000141F96560

static inline unsigned int FindKey_140983F90(KeyTable_140983F90* pTable, int nKey)
{
    if (nKey)
    {
        KeyBase_140983F90* pBase = pTable->pBase;
        for (unsigned int i = 0; i < pBase->nEntries; ++i)
        {
            if (nKey == pBase->pEntries[i].nKey)
                return i;
        }
    }
    return g_0000000141D38140;
}

// Binds each listed element's slot in the context's slot table, with the key read from the owner's table and the
// held flag from the context's checker for the owner's name.
// 0x0000000140983F90
void sub_0000000140983F90(void* pUnused, Slice_140984890* pElems, Slice_140984890* pFlags, Owner_140983F90* pOwner)
{
    Context_140983F90* pContext = (Context_140983F90*)g_00000001419ADDE0;
    SlotTable_1409846D0* pSlots = (SlotTable_1409846D0*)pContext->tSlots;
    KeyTable_140983F90* pTable = pOwner->pTable;
    Slice_140984890 tKeys = ((Table_140984890*)pTable)->sub_0000000140984890(FindKey_140983F90(pTable, g_0000000141E53590));
    Named_140983F90* pNamed = pOwner->pHolder->pNamed;
    const void* pName = pNamed ? (const void*)pNamed->tName : (const void*)g_0000000141F96560;
    bool bHeld = (**pContext->pppChecker)->Check(pName);
    unsigned int i = 0;
    if (i < pElems->nCount)
    {
        unsigned int nKeyStride = tKeys.nStride;
        char* pKeyData = tKeys.pData;
        do
        {
            const int* pElem = (const int*)(pElems->pData + i * pElems->nStride);
            sub_00000001409846D0(pSlots, pElem[1], pElem[0], *(const int*)(pKeyData + i * nKeyStride), bHeld, *(const bool*)(pFlags->pData + i * pFlags->nStride));
        } while (++i < pElems->nCount);
    }
}
