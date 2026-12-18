// 0x0000000140153010  Source/D2Client/Engine/Gfx.cpp
// After Iblis-Codex GFX_FreeGfxData (Source/D2Client/ENGINE/Gfx.cpp): frees the unit's graphics nodes (each one is
// first dropped from the skills manager's list at +0x328 and loses its light) and then its graphics data. D2R takes
// nodes and data from two locked pools (0x142A88860 / 0x142A88900, locks 0x142A888F8 / 0x142A88998) and frees the
// data's heap block at +0x28 when its capacity (+0x38) says it owns one.
struct D2UnitStrc;
struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct D2GfxListNodeStrc
{
    char _unk0x00[0x40];
    void* pLight;                                    // +0x40
    char _unk0x48[0x68];
    D2GfxListNodeStrc* pNext;                        // +0xB0
};

struct D2UnitGfxDataStrc
{
    char _unk0x000[0x28];
    void* pBlock;                                    // +0x28
    void* pUnk30;                                    // +0x30
    long long nCapacity;                             // +0x38
    char _unk0x040[0x400];
    D2GfxListNodeStrc* pList;                        // +0x440
};

struct D2GfxNodeRemoveArgs
{
    D2UnitStrc* pUnit;
    D2GfxListNodeStrc* pNode;
};

struct D2PoolLock;
struct D2Pool;

extern D2PoolLock g_0000000142A888F8;   // 0x0000000142A888F8
extern D2Pool g_0000000142A88860;   // 0x0000000142A88860
extern D2PoolLock g_0000000142A88998;   // 0x0000000142A88998
extern D2Pool g_0000000142A88900;   // 0x0000000142A88900

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
D2UnitGfxDataStrc* sub_000000014009A600(D2UnitStrc* pUnit);   // 0x000000014009A600
struct D2SkillsManager
{
    char _unk0x000[0x328];
    char tGfxList[0x8];                              // +0x328
};

D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001401536C0(void* pList, D2GfxNodeRemoveArgs* pArgs);   // 0x00000001401536C0
void sub_00000001400E33F0(void* pLight); // 0x00000001400E33F0
void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_0000000141230490(D2Pool* pPool, void* pMemory);   // 0x0000000141230490
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90

// 0x0000000140153010
void GFX_FreeGfxData(D2UnitStrc* pUnit)
{
    D2UnitGfxDataStrc* pGfxData = sub_000000014009A600(pUnit);
    D2GfxListNodeStrc* pNode = pGfxData->pList;
    pGfxData->pUnk30 = nullptr;
    while (pNode)
    {
        D2GfxListNodeStrc* pNext = pNode->pNext;
        void* pGfxList = sub_0000000140362360()->tGfxList;
        D2GfxNodeRemoveArgs tArgs = { pUnit, pNode };
        sub_00000001401536C0(pGfxList, &tArgs);
        if (pNode->pLight)
        {
            sub_00000001400E33F0(pNode->pLight);
        }

        sub_000000014122AD60(&g_0000000142A888F8);
        sub_0000000141230490(&g_0000000142A88860, pNode);
        sub_000000014122AD90(&g_0000000142A888F8);
        pNode = pNext;
    }

    if (pGfxData->nCapacity >= 0)
    {
        void* const pBlock = pGfxData->pBlock;
        DamageAllocator* const pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pBlock);
        pGfxData->pBlock = nullptr;
    }

    sub_000000014122AD60(&g_0000000142A88998);
    sub_0000000141230490(&g_0000000142A88900, pGfxData);
    sub_000000014122AD90(&g_0000000142A88998);
}
