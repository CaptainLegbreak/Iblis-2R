#include "D2Assert.h"
struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct BucketTable_140379BA0 : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_140379BA0() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_140379BA0() { Member_14006EFD0(this); }
};
struct Bits_140281330;
struct Quest;
struct Game { char pad[0x104]; unsigned char difficulty; unsigned char field105; unsigned char version; };
struct Record_140214DE0
{
    char pad00[0xA4];
    unsigned int nFormula;                  // 0xA4
};
struct Object_1401B5340;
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
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_000000014028D990(unsigned char version, Object_1401B5340* owner, void* stats, unsigned offset);   // 0x000000014028D990
bool sub_00000001402EE7A0(Game* game);   // 0x00000001402EE7A0
void sub_0000000140379890(Game* pGame, BucketTable_140379BA0* pFirst, BucketTable_140379BA0* pSecond);   // 0x0000000140379890
bool sub_000000014027AB90(int nLevel, BucketTable_140379BA0* pFirst, BucketTable_140379BA0* pSecond);   // 0x000000014027AB90
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// Whether the item can still give an entry for the level of its formula; tells the unit when it can't.
// 0x0000000140379BA0
bool sub_0000000140379BA0(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (sub_00000001402EE7A0(pGame))
    {
        int nClassId = -1;
        if (pItem)
            nClassId = pItem->dwClassId;
        Record_140214DE0* pRecord = sub_0000000140214DE0(pGame->version, nClassId);
        if (pRecord)
        {
            int nLevel = sub_000000014028D990(pGame->version, (Object_1401B5340*)pUnit, pItem, pRecord->nFormula);
            BucketTable_140379BA0 tFirst;
            BucketTable_140379BA0 tSecond;
            sub_0000000140379890(pGame, &tFirst, &tSecond);
            if (sub_000000014027AB90(nLevel, &tFirst, &tSecond))
                return true;
        }
    }
    D2_ASSERT(pUnit);
    pUnit->nSoundId = 0x14;
    pUnit->pSoundSync = pUnit;
    sub_0000000140262540(pUnit);
    pUnit->dwFlagEx |= 0x400;
    return false;
}
