#include "D2Assert.h"
struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct BucketTable_1403C59D0 : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_1403C59D0() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_1403C59D0() { Member_140079D20(this); }
};
struct Bits_1402CA820;
struct Quest;
struct Game { char pad[0x104]; unsigned char difficulty; unsigned char field105; unsigned char version; };
struct Record_14025BCE0
{
    char pad00[0xA4];
    unsigned int nFormula;                  // 0xA4
};
struct Object_1402019A0;
struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x000
    unsigned int dwClassId;                 // 0x004
    char pad08[0x20];
    char a28[0x8A];                         // 0x028
    unsigned short wB2;                     // 0x0B2
    char padB4[4];
    D2UnitStrc* pB8;                        // 0x0B8
    char padC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402C1D60(unsigned char version, Object_1402019A0* owner, void* stats, unsigned offset);   // 0x00000001402C1D60
bool sub_0000000140338D90(Game* game);   // 0x0000000140338D90
void sub_00000001403C5560(Game* pGame, BucketTable_1403C59D0* pFirst, BucketTable_1403C59D0* pSecond);   // 0x00000001403C5560
struct Entry_1402C3970;
Entry_1402C3970* sub_00000001402C3970(int nLevel, void* pSeed, BucketTable_1403C59D0* pFirst, BucketTable_1403C59D0* pSecond);   // 0x00000001402C3970
void sub_0000000140338EA0(Game* pGame, Entry_1402C3970* pEntry, unsigned char nKind);   // 0x0000000140338EA0
void sub_000000014033F8E0(Game* pGame);   // 0x000000014033F8E0

// Collects the entries and starts the one the level gives.
inline bool Start_1403C59D0(Game* pGame, D2UnitStrc* pUnit, int nLevel)
{
    BucketTable_1403C59D0 tFirst;
    BucketTable_1403C59D0 tSecond;
    sub_00000001403C5560(pGame, &tFirst, &tSecond);
    D2_ASSERT(pUnit);
    Entry_1402C3970* pEntry = sub_00000001402C3970(nLevel, pUnit->a28, &tFirst, &tSecond);
    if (!pEntry)
        return false;
    sub_0000000140338EA0(pGame, pEntry, 2);
    sub_000000014033F8E0(pGame);
    return true;
}

// Picks an entry for the level that the item's formula gives and starts it for the game; false when there is none.
// 0x00000001403C59D0
bool sub_00000001403C59D0(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    int nClassId = -1;
    if (pItem)
        nClassId = pItem->dwClassId;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, nClassId);
    if (!pRecord)
        return false;
    int nLevel = sub_00000001402C1D60(pGame->version, (Object_1402019A0*)pUnit, pItem, pRecord->nFormula);
    if (!nLevel || !sub_0000000140338D90(pGame))
        return false;
    return Start_1403C59D0(pGame, pUnit, nLevel);
}
