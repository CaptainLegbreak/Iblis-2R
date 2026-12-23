#include "D2Assert.h"
struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct BucketTable_1403C5870 : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_1403C5870() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_1403C5870() { Member_140079D20(this); }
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
    unsigned short nSoundId;                     // 0x0B2
    char padB4[4];
    D2UnitStrc* pSoundSync;                        // 0x0B8
    char padC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
int sub_00000001402C1D60(unsigned char version, Object_1402019A0* owner, void* stats, unsigned offset);   // 0x00000001402C1D60
bool sub_0000000140338D90(Game* game);   // 0x0000000140338D90
void sub_00000001403C5560(Game* pGame, BucketTable_1403C5870* pFirst, BucketTable_1403C5870* pSecond);   // 0x00000001403C5560
bool sub_00000001402C3C80(int nLevel, BucketTable_1403C5870* pFirst, BucketTable_1403C5870* pSecond);   // 0x00000001402C3C80
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

// Whether the item can still give an entry for the level of its formula; tells the unit when it can't.
// 0x00000001403C5870
bool sub_00000001403C5870(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (sub_0000000140338D90(pGame))
    {
        int nClassId = -1;
        if (pItem)
            nClassId = pItem->dwClassId;
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pGame->version, nClassId);
        if (pRecord)
        {
            int nLevel = sub_00000001402C1D60(pGame->version, (Object_1402019A0*)pUnit, pItem, pRecord->nFormula);
            BucketTable_1403C5870 tFirst;
            BucketTable_1403C5870 tSecond;
            sub_00000001403C5560(pGame, &tFirst, &tSecond);
            if (sub_00000001402C3C80(nLevel, &tFirst, &tSecond))
                return true;
        }
    }
    D2_ASSERT(pUnit);
    pUnit->nSoundId = 0x14;
    pUnit->pSoundSync = pUnit;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return false;
}
