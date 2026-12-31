extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

// std::shared_ptr control block.
struct RefCount_140082120
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline bool AddRefIfUsed()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct Biome_1404C0F70
{
    char _unk0x00[0x168];
    const char* szFile;                     // 0x168
};
struct BiomeRef_1404C0F70
{
    Biome_1404C0F70* p;                     // 0x00
    RefCount_140082120* pRefCount;          // 0x08

    __forceinline BiomeRef_1404C0F70(const BiomeRef_1404C0F70& tOther) : p(tOther.p), pRefCount(tOther.pRefCount)
    {
        if (pRefCount && !pRefCount->AddRefIfUsed())
            p = nullptr;
    }
    __forceinline ~BiomeRef_1404C0F70()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    __forceinline Biome_1404C0F70* operator->() const { return p; }
};
struct Scene_1404C0F70
{
    char _unk0x00[0x38];
    BiomeRef_1404C0F70 tBiome;              // 0x38

    __forceinline BiomeRef_1404C0F70 GetBiome() const { return tBiome; }
};
struct SceneRef_1404C0F70
{
    Scene_1404C0F70* p;                     // 0x00
    RefCount_140082120* pRefCount;          // 0x08

    __forceinline ~SceneRef_1404C0F70()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_140082120* const pCount = pRefCount;
                pCount->Destroy();
                const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nLeft - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
struct Preset_1404C0F70;
struct RoomEx_1404C0F70
{
    void* p00;
    Preset_1404C0F70* p08;                  // 0x08
};
struct Level_1404C0F70
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct Room_1404C0F70
{
    char _unk0x00[0x40];
    RoomEx_1404C0F70* p40;                  // 0x40
    char _unk0x48[0x2C];
    int nType;                              // 0x74
    char _unk0x78[0x18];
    Level_1404C0F70* pLevel;                // 0x90
};
struct Scenes_1404C0F70
{
    SceneRef_1404C0F70 sub_00000001404C1E40(Preset_1404C0F70* pPreset);   // 0x00000001404C1E40
};
struct Unit
{
    char _unk0x00[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Record14029FB60
{
    char _unk0x00[0xC];
    unsigned char nBiome;                   // 0x0C
};
Record14029FB60* sub_0000000140257E10(unsigned char nSlot, int nId);   // 0x0000000140257E10
extern const char* const g_000000014164BF80[];   // 0x000000014164BF80

static __forceinline unsigned char UnitGetGameVersion(const Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
static __forceinline int ROOM_GetLevelId(const Room_1404C0F70* pRoom)
{
    return pRoom->pLevel->nLevelId;
}

// Gives the file that describes the biome a room belongs to.
// Debug twin: 0x00000001410A7D20
// 0x00000001404C0F70
const char* sub_00000001404C0F70(Scenes_1404C0F70* pScenes, const Room_1404C0F70* pRoom)
{
    const char* szFile = nullptr;
    const unsigned char nVersion = sub_000000014006B290(g_PlayerIndex) ? UnitGetGameVersion(sub_000000014006B290(g_PlayerIndex)) : g_0000000141C78ABF;
    if (pRoom->nType == 2)
    {
        const SceneRef_1404C0F70 tScene = pScenes->sub_00000001404C1E40(pRoom->p40->p08);
        if (tScene.p)
            szFile = tScene.p->GetBiome()->szFile;
    }
    else if (pRoom->nType == 1)
    {
        if (pRoom->pLevel->nLevelId == 117)
            szFile = "data/hd/env/biome/expansion_ruins_snow.json";
        else
            szFile = g_000000014164BF80[sub_0000000140257E10(nVersion, ROOM_GetLevelId(pRoom))->nBiome];
    }
    return szFile;
}
