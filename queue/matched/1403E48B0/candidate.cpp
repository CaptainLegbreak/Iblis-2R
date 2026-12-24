struct HeapAllocator_1403E48B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct D2GameStrc;

// The links kept for a unit of type 1 (reached through its unit data).
struct Links_1403E48B0;
struct Link_1403E48B0
{
    int nUnitId;                            // 0x00
    char pad04[4];
    Link_1403E48B0* pNext;                  // 0x08
};

struct Links_1403E48B0
{
    char pad00[0x38];
    unsigned short nFlags;                  // 0x38
    char pad3A[0x26];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int bOwned;                             // 0x6C
    Link_1403E48B0* pLinks;                 // 0x70
};

struct UnitData_1403E48B0
{
    char pad00[0x30];
    Links_1403E48B0* pLinks;                // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                           // 0x08
    char pad0C[4];
    UnitData_1403E48B0* pUnitData;          // 0x10
};

void* sub_00000001403E4640(D2GameStrc* pGame, D2UnitStrc* pUnit, int n18, int n1C, int n2C, short n30);   // 0x00000001403E4640

inline Links_1403E48B0* GetLinks_1403E48B0(D2UnitStrc* pUnit)
{
    return pUnit->pUnitData ? pUnit->pUnitData->pLinks : nullptr;
}

// Spawns nCount units for pOwner through 0x1403E4640; each spawned unit of type 1 is marked as owned by pOwner, and
// when pOwner is of type 1 too it records the spawned unit's id in its list. Returns whether any spawn succeeded.
// 0x00000001403E48B0
int sub_00000001403E48B0(D2GameStrc* pGame, D2UnitStrc* pOwner, int nId, int nUnused, int n2C, int nCount, short n30)
{
    if (!pOwner)
        return 0;
    int nOwnerId = pOwner->id;
    int bResult = 0;
    for (int i = 0; i < nCount; ++i)
    {
        D2UnitStrc* pUnit = (D2UnitStrc*)sub_00000001403E4640(pGame, pOwner, nId, 1, n2C, n30);
        if (!pUnit)
            continue;
        bResult = 1;
        if (pUnit->dwUnitType == 1)
        {
            Links_1403E48B0* pLinks = GetLinks_1403E48B0(pUnit);
            pLinks->nFlags &= ~3;
            pLinks->nOwnerId = nOwnerId;
            pLinks->bOwned = 1;
            pLinks->pGame = pGame;
        }
        if (pOwner->dwUnitType == 1)
        {
            Links_1403E48B0* pLinks = GetLinks_1403E48B0(pOwner);
            sub_000000014075F1C0();
            Link_1403E48B0* pLink = (Link_1403E48B0*)reinterpret_cast<HeapAllocator_1403E48B0*>((char*)&allocator)->Alloc(0x10, 0x10);
            *pLink = Link_1403E48B0();
            pLink->nUnitId = pUnit->id;
            if (pLinks->pLinks)
                pLink->pNext = pLinks->pLinks;
            pLinks->pLinks = pLink;
        }
    }
    return bResult;
}
