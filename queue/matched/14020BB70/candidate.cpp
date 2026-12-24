struct Table_14020BB70
{
    char _unk0x00[0x78];
};

struct Entry_14020BB70
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_14020BB70_Kind
{
    MODE_14020BB70_0 = 0,
    MODE_14020BB70_1 = 1,
};

struct Mode_14020BB70
{
    Mode_14020BB70_Kind nMode;      // 0x00
};

struct StatList
{
    char _unk0x00[0x1C];
    int flags;                      // 0x1C
    char _unk0x20[0x10];
    Table_14020BB70 tPrimary;       // 0x30
    Table_14020BB70 tSecondary;     // 0xE8
};

struct StatRecord
{
    char _unk0x00[5];
    unsigned char nFlags;           // 0x05
    char _unk0x06[0x0E];
    unsigned char nShift;           // 0x14
    char _unk0x15[0x13];
    int nMinimum;                   // 0x28
};

struct Entry_14020B870;
struct Table_14020B870;
Entry_14020B870* sub_000000014020B870(Table_14020B870* pTable, int nKey);   // 0x000000014020B870

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_14020BB70* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x000000014020BB70
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord)
{
    Entry_14020BB70* pEntry = ((Entry_14020BB70*)sub_000000014020B870((Table_14020B870*)(pStatList->flags < 0 ? &pStatList->tSecondary : &pStatList->tPrimary), nKey));
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pRecord && (pRecord->nFlags & 2) && pStatList->flags < 0)
    {
        Mode_14020BB70* pModeLocal = *(Mode_14020BB70**)((char*)pStatList + 0xA0);
    Mode_14020BB70*& pMode = pModeLocal;
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pRecord->nMinimum)
                nValue = pRecord->nMinimum << pRecord->nShift;
        }
    }
    return nValue;
}
