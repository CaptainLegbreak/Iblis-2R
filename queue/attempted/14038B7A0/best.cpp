struct Unit_14038B7A0
{
    char pad00[8];
    int nUnitId;                        // 0x08
};
struct Spawned_14038B7A0
{
    char pad00[0x78];
    void* pOwner;                       // 0x78
};
struct UnitData_14038B7A0
{
    char pad00[0x38];
    Spawned_14038B7A0* pSpawned;        // 0x38
};
struct Result_14038B7A0
{
    int nType;                          // 0x00
    char pad04[4];
    int nUnitId;                        // 0x08
    char pad0C[4];
    UnitData_14038B7A0* pData;          // 0x10
};
struct Pending_14038B7A0
{
    char pad00[8];
    void* pObject;                      // 0x08
};
#pragma pack(push, 4)
struct Node_14038B7A0
{
    int nType;                          // 0x000
    char pad004[0xA4];
    int nBlocked;                       // 0x0A8
    char pad0AC[7];
    bool bSpawned;                      // 0x0B3
    char pad0B4[8];
    int nSpawnedId;                     // 0x0BC
    char pad0C0[0x70];
    Pending_14038B7A0* pPending;        // 0x130
    char pad138;
    bool bPendingGiven;                 // 0x139
    char pad13A[2];
    int nOwnerId;                       // 0x13C
    char pad140[0x1D0];
    Node_14038B7A0* pNext;              // 0x310
};
#pragma pack(pop)
struct Level_14038B7A0
{
    char pad00[0x21D8];
    Node_14038B7A0** ppNodes;           // 0x21D8
};
struct Context_14038B7A0
{
    Level_14038B7A0* pLevel;            // 0x00
    Unit_14038B7A0* pUnit;              // 0x08
    void* pRoom;                        // 0x10
    char pad18[0x10];
    int nX;                             // 0x28
    int nY;                             // 0x2C
};

Result_14038B7A0* sub_000000014036BC40(Level_14038B7A0* pLevel, int nX, int nY, void* pRoom, int nUnused, short nFlags);   // 0x000000014036BC40

// Finds the first node of type 0x21 in the level, records the unit's id on it and, once,
// spawns its object at the context's position, handing any pending object to what spawned.
// 0x000000014038B7A0
void sub_000000014038B7A0(Context_14038B7A0* pContext)
{
    Node_14038B7A0** ppNodes = pContext->pLevel->ppNodes;
    if (!ppNodes)
        return;
    Node_14038B7A0* pNode = *ppNodes;
    if (!pNode)
        return;
    do
    {
        if (pNode->nType == 0x21)
            goto found;
        pNode = pNode->pNext;
    } while (pNode);
    return;
found:

    pNode->nOwnerId = pContext->pUnit ? pContext->pUnit->nUnitId : -1;
    if (pNode->nBlocked || pNode->bSpawned)
        return;

    int nUnused;
    Result_14038B7A0* pResult = sub_000000014036BC40(pContext->pLevel, pContext->nX, pContext->nY, pContext->pRoom, nUnused, 0x202);
    if (!pResult)
        return;
    pNode->nSpawnedId = pResult->nUnitId;
    pNode->bSpawned = true;
    Spawned_14038B7A0* pSpawned = (pResult->nType == 1 && pResult->pData) ? pResult->pData->pSpawned : nullptr;
    Pending_14038B7A0* pPending = pNode->pPending;
    if (pPending && pPending->pObject && !pNode->bPendingGiven)
    {
        pSpawned->pOwner = pPending;
        pNode->pPending = nullptr;
        pNode->bPendingGiven = true;
    }
}
