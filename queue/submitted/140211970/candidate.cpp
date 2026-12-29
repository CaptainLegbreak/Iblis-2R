struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IAllocator_415AEB00
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void Free(void* pMemory);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct D2DrlgLevelStrc;
struct D2DrlgWarpNode_140211970
{
    void* pUnk0;                            // 0x00
    D2DrlgWarpNode_140211970* pNext;        // 0x08
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x18];
    unsigned long long nWarpCount18;              // 0x18
    char unk0x20[0x48 - 0x20];
    D2DrlgRoomStrc* pDrlgRoomNext;          // 0x48
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x70 - 0x54];
    unsigned char nType;                  // 0x70
    char unk0x71[7];
    D2DrlgWarpNode_140211970* pWarps;       // 0x78
};
struct D2DrlgStrc
{
    char unk0x000[0x868];
    D2DrlgLevelStrc* pLevel;                // 0x868
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x10];
    D2DrlgRoomStrc* pFirstRoomEx;           // 0x010
    char unk0x018[0x1B8 - 0x18];
    D2DrlgLevelStrc* pNextLevel;            // 0x1B8
    char unk0x1C0[8];
    D2DrlgStrc* pLevel1C8;                      // 0x1C8
    char unk0x1D0[0x1F8 - 0x1D0];
    int nLevelId;                           // 0x1F8
};

struct Data_140281190
{
    int n0;                                 // 0x00: the first of eight level ids
};
Data_140281190* sub_0000000140281190(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId);   // 0x0000000140281190
// iblis: differs the owner is the drlg, as in 0x0000000140211890, and the context is the data set version
D2DrlgLevelStrc* sub_0000000140211B60(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId);   // 0x0000000140211B60
// iblis: differs the owner is the drlg and the item a level, as in 6 other units; the context is the data set version

__forceinline D2DrlgLevelStrc* DRLG_GetLevel(unsigned char nVersion, D2DrlgStrc* pDrlg, int nLevelId)
{
    for (D2DrlgLevelStrc* pLevel = pDrlg->pLevel; pLevel; pLevel = pLevel->pNextLevel)
    {
        if (pLevel->nLevelId == nLevelId)
            return pLevel;
    }
    return sub_0000000140211B60(nVersion, pDrlg, nLevelId);
}
__forceinline void DRLGROOM_FreeWarps(D2DrlgRoomStrc* pRoom)
{
    D2DrlgWarpNode_140211970* pNode = pRoom->pWarps;
    while (pNode)
    {
        D2DrlgWarpNode_140211970* pOld = pNode;
        pNode = pNode->pNext;
        sub_000000014075F1C0();
        reinterpret_cast<IAllocator_415AEB00*>(reinterpret_cast<char*>(&allocator))->Free(pOld);
    }
    pRoom->pWarps = nullptr;
}

// Whether the level can be taken down: none of its rooms, nor of those that lead to it, is in use. If so, the rooms around it
// forget their ways to it.
// 0x0000000140211970
int sub_0000000140211970(unsigned char nVersion, D2DrlgLevelStrc* pLevel)
{
    for (D2DrlgRoomStrc* pRoom = pLevel->pFirstRoomEx; pRoom; pRoom = pRoom->pDrlgRoomNext)
    {
        if (pRoom->nType <= 3 || (pRoom->dwFlags & 0x100000) != 0)
            return 0;
    }
    int* pVis = &sub_0000000140281190(nVersion, pLevel->pLevel1C8, pLevel->nLevelId)->n0;
    for (int i = 0; i < 8; ++i)
    {
        if (pVis[i] == 0)
            continue;
        D2DrlgLevelStrc* pOther = DRLG_GetLevel(nVersion, pLevel->pLevel1C8, pVis[i]);
        D2DrlgRoomStrc* pRoom = pOther->pFirstRoomEx;
        if (!pRoom)
            continue;
        int* pOtherVis = &sub_0000000140281190(nVersion, pOther->pLevel1C8, pOther->nLevelId)->n0;
        unsigned int nFlags = 0;
        for (int j = 0; j < 8; ++j)
        {
            if (pOtherVis[j] == pLevel->nLevelId)
                nFlags |= 1 << (j + 4);
        }
        for (; pRoom; pRoom = pRoom->pDrlgRoomNext)
        {
            if ((pRoom->dwFlags & nFlags) != 0 && (pRoom->nType <= 3 || (pRoom->dwFlags & 0x100000) != 0))
                return 0;
        }
        for (pRoom = pOther->pFirstRoomEx; pRoom; pRoom = pRoom->pDrlgRoomNext)
        {
            if ((pRoom->dwFlags & nFlags) != 0)
            {
                DRLGROOM_FreeWarps(pRoom);
                pRoom->nWarpCount18 = 0;
            }
        }
    }
    return 1;
}
