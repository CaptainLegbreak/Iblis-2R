// 0x000000014013C4B0  can this item be used in the requested way (mask bit 1 or 2), and if it is a charged
// item type (0x12), does it still have charges (stat 70)?
#include "D2Assert.h"
struct StatList;
struct StatRecord;
struct D2UnitStrc
{
    int type;                   // 0x00
    unsigned classId;           // 0x04
    char pad08[0x80];
    StatList* stats;            // 0x88
    char pad90[0x12d];
    unsigned char tableIndex;   // 0x1BD
};
struct Record_140214DE0 { char pad00[0x12c]; bool bUsable; char pad12d; unsigned short nKind; char tail[0x1c0 - 0x130]; };
struct Record_1400DD5D0 { char data[0x144]; };
struct Group_1401FC170 { char pad00[8]; bool bAlternate; };
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned);   // 0x0000000140214DE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);         // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);                          // 0x000000014020BB70
int sub_00000001400AE610(D2UnitStrc* p);                                  // 0x00000001400AE610
Group_1401FC170* sub_00000001401FC170(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001401FC170

inline Record_140214DE0* BaseRecord(D2UnitStrc* item) { auto record = sub_0000000140214DE0(item->tableIndex, item->classId); D2_ASSERT(record); return record; }

inline int GetCharges(D2UnitStrc* item)
{
    StatList* stats = item->stats;
    if (!stats)
        return 0;
    auto record = sub_00000001400DD5D0(item->tableIndex, 70);
    if (!record)
        return 0;
    return GetTotal(stats, 70 << 16, reinterpret_cast<StatRecord*>(record));
}

inline bool HasCharges(D2UnitStrc* item)
{
    if (item->type == 4)
    {
        auto record = sub_0000000140214DE0(item->tableIndex, item->classId);
        D2_ASSERT(record);
        if (record->nKind == 0x12)
        {
            if (GetCharges(item) > 0)
                return true;
            return false;
        }
    }
    return true;
}

// 0x000000014013C4B0
bool sub_000000014013C4B0(D2UnitStrc* item, int nMask)
{
    bool bResult = false;
    if (item)
    {
        Group_1401FC170* pUse = sub_00000001401FC170(item->tableIndex, item);
        if (item->type == 4 && BaseRecord(item)->bUsable && pUse && !sub_00000001400AE610(item)
            && (nMask & (pUse->bAlternate ? 2 : 1)))
            bResult = HasCharges(item);
    }
    return bResult;
}
