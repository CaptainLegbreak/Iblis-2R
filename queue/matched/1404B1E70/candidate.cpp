// iblis: std:c++17
struct D2GameStrc;

// Where a monster's owner is recorded: the game and the owner's unit type and id.
struct D2OwnerRefStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                               // +0x60
    int nOwnerId;                                    // +0x68
    int nOwnerType;                                  // +0x6C
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2OwnerRefStrc* pOwnerRef;                       // +0x38
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    char _unk0x04[0x0C];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

// The pet AI's parameters (0x1404B85A0 fills them): search flags at +0x27, the id checked on candidates at +0xA0.
struct D2RecordStrc
{
    char unk0x00[0x27];
    unsigned char nSearchFlags;                      // 0x27
    char unk0x28[0x78];
    short nId;                                       // 0xA0
};

// What the unit iterators hand each callback: the unit found so far and the parameters.
struct D2SearchStrc
{
    D2UnitStrc* pFound;                              // 0x00
    D2RecordStrc* pRecord;                           // 0x08
};

struct Info_1404B1E00;
struct Search_1404B1E00;

D2UnitStrc* sub_00000001403772D0(D2GameStrc*, int, int);   // 0x00000001403772D0
unsigned int sub_000000014029D380(D2UnitStrc* pUnit, int nIndex);   // 0x000000014029D380
void sub_000000014037E3D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, D2UnitStrc*, D2SearchStrc*), D2SearchStrc* pSearch);   // 0x000000014037E3D0
void sub_0000000140365260(D2GameStrc* pGame, D2UnitStrc* pUnit, void (*pfCallback)(void*, void*, D2UnitStrc*, Search_1404B1E00*), D2SearchStrc* pSearch, bool bFlag);   // 0x0000000140365260
void sub_00000001404B1DC0(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch);   // 0x00000001404B1DC0
void sub_00000001404B1E00(void* pUnused1, void* pUnused2, D2UnitStrc* pUnit, Search_1404B1E00* pSearch);   // 0x00000001404B1E00
void sub_00000001404B1E50(void* pGame, D2UnitStrc* pUnit, D2SearchStrc* pSearch);   // 0x00000001404B1E50

// The monster's owner, looked up from the reference its monster data keeps (null when it has none).
inline D2UnitStrc* GetOwner_1404B1E70(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
    {
        D2OwnerRefStrc* pRef = pUnit->pMonsterData->pOwnerRef;
        if (pRef && pRef->pGame)
            return sub_00000001403772D0(pRef->pGame, pRef->nOwnerType, pRef->nOwnerId);
    }
    return nullptr;
}

// Picks the unit a pet acts for: its owner when that qualifies, else the unit itself, else one found among the
// owner's units, its pets, or the owner's units again with the third callback.
// 0x00000001404B1E70
D2UnitStrc* sub_00000001404B1E70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2RecordStrc* pParams)
{
    if (!pUnit)
        return nullptr;

    D2UnitStrc* pOwner = GetOwner_1404B1E70(pUnit);
    if (pOwner && !sub_000000014029D380(pOwner, pParams->nId) && (pParams->nSearchFlags & 4))
        return pOwner;

    if (!sub_000000014029D380(pUnit, pParams->nId))
        return pUnit;

    if (!pOwner)
        return nullptr;

    D2SearchStrc tSearch;
    if (pParams->nSearchFlags & 4)
    {
        tSearch = { nullptr, pParams };
        sub_000000014037E3D0(pGame, pOwner, sub_00000001404B1DC0, &tSearch);
        if (tSearch.pFound)
            return tSearch.pFound;
    }

    if (!(pParams->nSearchFlags & 2))
        return nullptr;

    tSearch = { nullptr, pParams };
    sub_0000000140365260(pGame, pOwner, sub_00000001404B1E00, &tSearch, false);
    if (tSearch.pFound)
        return tSearch.pFound;

    D2SearchStrc tOwned = { nullptr, pParams };
    sub_000000014037E3D0(pGame, pOwner, sub_00000001404B1E50, &tOwned);
    if (tOwned.pFound)
        return tOwned.pFound;
    return nullptr;
}
