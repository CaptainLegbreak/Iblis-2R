#include "D2Assert.h"
struct D2BucketNode;
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct BucketTable_140379D00 : D2BucketTable
{
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    BucketTable_140379D00() { nBucketCount = 8; nSize = 0; pBuckets = nullptr; fMaxLoadFactor = 1.0f; }
    ~BucketTable_140379D00() { Member_14006EFD0(this); }
};
struct Bits_140281330;
struct Quest;
struct Client_140379D00;
struct Game { char pad[0x104]; unsigned char difficulty; unsigned char field105; unsigned char version; char pad107[0x138 - 0x107]; Client_140379D00* pClients; };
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
    char padB4[4];
    char padC0[0x64];
    unsigned int dwFlagEx;                  // 0x124
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_000000014028D990(unsigned char version, Object_1401B5340* owner, void* stats, unsigned offset);   // 0x000000014028D990
bool sub_00000001402EE7A0(Game* game);   // 0x00000001402EE7A0
void sub_0000000140379890(Game* pGame, BucketTable_140379D00* pFirst, BucketTable_140379D00* pSecond);   // 0x0000000140379890
// iblis: differs the same function, seen through the types this unit uses
struct Entry_14027A880;
Entry_14027A880* sub_000000014027A880(int nLevel, void* pSeed, BucketTable_140379D00* pFirst, BucketTable_140379D00* pSecond);   // 0x000000014027A880
void sub_00000001402EE8B0(Game* pGame, Entry_14027A880* pEntry, unsigned char nKind);   // 0x00000001402EE8B0
struct Client_140379D00
{
    char pad000[0x4];
    int nState;                             // 0x004
    char pad008[0x628 - 0x8];
    Client_140379D00* pNext;                // 0x628
};
void sub_00000001402F48E0(Client_140379D00* pClient, int nKind);   // 0x00000001402F48E0
// iblis: differs its definition is one jump, which shows no parameters; this caller sets the client and a 0

// Collects the entries and starts the one the level gives.
inline bool Start_140379D00(Game* pGame, D2UnitStrc* pUnit, int nLevel)
{
    BucketTable_140379D00 tFirst;
    BucketTable_140379D00 tSecond;
    sub_0000000140379890(pGame, &tFirst, &tSecond);
    D2_ASSERT(pUnit);
    Entry_14027A880* pEntry = sub_000000014027A880(nLevel, pUnit->a28, &tFirst, &tSecond);
    if (!pEntry)
        return false;
    sub_00000001402EE8B0(pGame, pEntry, 2);
    for (Client_140379D00* pClient = pGame->pClients; pClient; pClient = pClient->pNext)
        if (pClient->nState == 4)
            sub_00000001402F48E0(pClient, 0);
    return true;
}

// Picks an entry for the level that the item's formula gives and starts it for the game; false when there is none.
// 0x0000000140379D00
bool sub_0000000140379D00(Game* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    int nClassId = -1;
    if (pItem)
        nClassId = pItem->dwClassId;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pGame->version, nClassId);
    if (!pRecord)
        return false;
    int nLevel = sub_000000014028D990(pGame->version, (Object_1401B5340*)pUnit, pItem, pRecord->nFormula);
    if (!nLevel || !sub_00000001402EE7A0(pGame))
        return false;
    return Start_140379D00(pGame, pUnit, nLevel);
}
