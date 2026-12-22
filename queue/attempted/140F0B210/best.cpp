// A 0x20-byte row of a constant table; only its first word is read here.
struct Row_140F0B210
{
    int nId;                                // 0x00
    char unk0x04[0x1C];
};
extern const Row_140F0B210 g_000000014165B164[];   // 0x000000014165B164

struct Item_140F0B210
{
    char unk0x00[0x58];
    int nRow;                               // 0x58
};

struct Desc_140F0B210
{
    char unk0x00[0x88];
    Item_140F0B210** ppItems;               // 0x88
    char unk0x90[0xA8 - 0x90];
    int* pValues;                           // 0xA8
};

struct Entry_140F0B210
{
    char unk0x00[0x10];
};

struct List_140F0B210
{
    unsigned int nCount;                    // 0x00
    char unk0x04[0x0C];
    Entry_140F0B210 aEntries[1];            // 0x10
};

struct Owner_140F0B210;
struct Target_140F0B210;
Target_140F0B210* sub_0000000140F0B100(Owner_140F0B210* pOwner, int nId, int nValue, int nFlags);   // 0x0000000140F0B100
void sub_0000000140F0AAD0(Target_140F0B210* pTarget, Entry_140F0B210* pEntry, int nId);   // 0x0000000140F0AAD0

// For each entry of the list, finds the target for its item's row id and value and hands it the entry.
// 0x0000000140F0B210
void sub_0000000140F0B210(Owner_140F0B210* pOwner, Desc_140F0B210* pDesc, List_140F0B210* pList, int nFlags)
{
    unsigned int nCount = pList->nCount;
    Item_140F0B210** ppItems = pDesc->ppItems;
    int* pValues = pDesc->pValues;
    Entry_140F0B210* pEntry = pList->aEntries;
    for (unsigned long long i = 0; i < nCount; ++i, ++pEntry, ++pValues)
    {
        int nId = g_000000014165B164[ppItems[i]->nRow].nId;
        Target_140F0B210* pTarget = sub_0000000140F0B100(pOwner, nId, *pValues, nFlags);
        if (pTarget)
            sub_0000000140F0AAD0(pTarget, pEntry, nId);
    }
}
