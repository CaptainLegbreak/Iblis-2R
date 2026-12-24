// A 0x20-byte row of a constant table; only its first word is read here.
struct Row_140E86EE0
{
    int nId;                                // 0x00
    char unk0x04[0x1C];
};
extern const Row_140E86EE0 g_00000001415793C4[];   // 0x00000001415793C4

struct Item_140E86EE0
{
    char unk0x00[0x58];
    int nRow;                               // 0x58
};

struct Desc_140E86EE0
{
    char unk0x00[0x88];
    Item_140E86EE0** ppItems;               // 0x88
    char unk0x90[0xA8 - 0x90];
    int* pValues;                           // 0xA8
};

struct Entry_140E86EE0
{
    char unk0x00[0x10];
};

struct List_140E86EE0
{
    unsigned int nCount;                    // 0x00
    char unk0x04[0x0C];
    Entry_140E86EE0 aEntries[1];            // 0x10
};

struct Owner_140E86EE0;
struct Target_140E86EE0;
Target_140E86EE0* sub_0000000140E86DD0(Owner_140E86EE0* pOwner, int nId, int nValue, int nFlags);   // 0x0000000140E86DD0
void sub_0000000140E867A0(Target_140E86EE0* pTarget, Entry_140E86EE0* pEntry, int nId);   // 0x0000000140E867A0

// For each entry of the list, finds the target for its item's row id and value and hands it the entry.
// 0x0000000140E86EE0
void sub_0000000140E86EE0(Owner_140E86EE0* pOwner, Desc_140E86EE0* pDesc, List_140E86EE0* pList, int nFlags)
{
    unsigned int nCount = pList->nCount;
    Item_140E86EE0** ppItems = pDesc->ppItems;
    int* pValues = pDesc->pValues;
    Entry_140E86EE0* pEntry = pList->aEntries;
    for (unsigned long long i = 0; i < nCount; ++i, ++pEntry, ++pValues)
    {
        int nId = g_00000001415793C4[ppItems[i]->nRow].nId;
        Target_140E86EE0* pTarget = sub_0000000140E86DD0(pOwner, nId, *pValues, nFlags);
        if (pTarget)
            sub_0000000140E867A0(pTarget, pEntry, nId);
    }
}
