// 0x000000014016A7C0  can this item be used in the requested way (mask bit 1 or 2), and if it is a charged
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
struct Record_14025BCE0 { char pad00[0x12c]; bool bUsable; char pad12d; unsigned short nKind; char tail[0x1c0 - 0x130]; };
struct Record_1400F94C0 { char data[0x144]; };
struct Group_1402414C0 { char pad00[8]; bool bAlternate; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char, unsigned);   // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char, int);         // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);                          // 0x0000000140250F10
int sub_00000001400C5B40(D2UnitStrc* p);                                  // 0x00000001400C5B40
Group_1402414C0* sub_00000001402414C0(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001402414C0

inline Record_14025BCE0* BaseRecord(D2UnitStrc* item) { auto record = sub_000000014025BCE0(item->tableIndex, item->classId); D2_ASSERT(record); return record; }

inline int GetCharges(D2UnitStrc* item)
{
    StatList* stats = item->stats;
    if (!stats)
        return 0;
    auto record = sub_00000001400F94C0(item->tableIndex, 70);
    if (!record)
        return 0;
    return GetTotal(stats, 70 << 16, reinterpret_cast<StatRecord*>(record));
}

inline bool HasCharges(D2UnitStrc* item)
{
    if (item->type == 4)
    {
        auto record = sub_000000014025BCE0(item->tableIndex, item->classId);
        if (record && record->nKind == 0x12)
        {
            if (GetCharges(item) > 0)
                return true;
            return false;
        }
    }
    return true;
}

// 0x000000014016A7C0
bool sub_000000014016A7C0(D2UnitStrc* item, int nMask)
{
    bool bResult = false;
    if (item)
    {
        Group_1402414C0* pUse = sub_00000001402414C0(item->tableIndex, item);
        if (item->type == 4 && BaseRecord(item)->bUsable && pUse && !sub_00000001400C5B40(item)
            && (nMask & (pUse->bAlternate ? 2 : 1)))
            bResult = HasCharges(item);
    }
    return bResult;
}
