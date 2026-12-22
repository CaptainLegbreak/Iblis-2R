struct Table_140250EA0
{
    char _unk0x00[0xB8];
};

struct Entry_140250EA0
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_140250EA0_Kind
{
    MODE_140250EA0_0 = 0,
    MODE_140250EA0_1 = 1,
};

struct Mode_140250EA0
{
    Mode_140250EA0_Kind nMode;      // 0x00
};

struct StatList
{
    char _unk0x00[0x1C];
    int flags;                      // 0x1C
    char _unk0x20[0x10];
    Table_140250EA0 tPrimary;       // 0x30
    Table_140250EA0 tSecondary;     // 0xE8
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

struct Entry_140250C10;
struct Table_140250C10;
Entry_140250C10* sub_0000000140250C10(Table_140250C10* pTable, int nKey);   // 0x0000000140250C10

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_140250EA0* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x0000000140250EA0
int sub_0000000140250EA0(StatList* pStatList, int nKey, StatRecord* pRecord)
{
    Entry_140250EA0* pEntry = ((Entry_140250EA0*)sub_0000000140250C10((Table_140250C10*)&pStatList->tPrimary, nKey));
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pRecord && (pRecord->nFlags & 2) && pStatList->flags < 0)
    {
        Mode_140250EA0* pModeLocal = *(Mode_140250EA0**)((char*)pStatList + 0xE0);
    Mode_140250EA0*& pMode = pModeLocal;
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pRecord->nMinimum)
                nValue = pRecord->nMinimum << pRecord->nShift;
        }
    }
    return nValue;
}
