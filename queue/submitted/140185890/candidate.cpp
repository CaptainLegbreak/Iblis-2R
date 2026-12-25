#include <cstring>

struct D2DynamicPathStrc
{
    unsigned short nFractX;                 // 0x00
    unsigned short nX;                      // 0x02
    unsigned short nFractY;                 // 0x04
    unsigned short nY;                      // 0x06
    char _unk0x08[0x8];
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct D2MissileDataStrc
{
    char _unk0x00[0x14];
    float flCurrentFrame;                   // 0x14
    char _unk0x18[0x28 - 0x18];
    int nTargetType;                        // 0x28
    unsigned int nTargetId;                 // 0x2C
    int nData;                              // 0x30
    int nData2;                             // 0x34
    char _unk0x38[0x50 - 0x38];
    int nHoming;                            // 0x50
    char _unk0x54[0x58 - 0x54];
    bool bHoming;                           // 0x58
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char _unk0x00C[0x10 - 0x0C];
    D2MissileDataStrc* pMissileData;        // 0x010
    char _unk0x018[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x028
    char _unk0x030[0x38 - 0x30];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char _unk0x040[0x5C - 0x40];
    int nCurrentFramePrecise;               // 0x05C
    int nPreviousFramePrecise;              // 0x060
};

struct MissileExtra_140185890
{
    int a[4];
};
struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGfxArg;                            // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    char _unk0x44[0x68 - 0x44];
    int castId;                             // 0x68
    char _unk0x6C[0x4];
    int nInitFunc;                          // 0x70
    int nInitArg;                           // 0x74
    char _unk0x78[0x4];
    bool bRemote;                           // 0x7C
    int nRemoteArg;                         // 0x80
    MissileExtra_140185890 tExtra;          // 0x84
};

// The message that creates a missile on this client.
struct Message_140185890
{
    int n00;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
    int nTargetX;                           // 0x0C
    int nTargetY;                           // 0x10
    int nRemoteArg;                         // 0x14
    int nTargetId;                          // 0x18
    unsigned char nTargetType;              // 0x1C
    int nOriginId;                          // 0x20
    unsigned char nOriginType;              // 0x24
    unsigned short nFrame;                  // 0x26
    unsigned short nMissile;                // 0x28
    unsigned int dwOwnerId;                 // 0x2C
    unsigned char nOwnerType;               // 0x30
    unsigned char nSkillLevel;              // 0x31
    unsigned char nPierce;                  // 0x32
    int nData;                              // 0x34
    int nData2;                             // 0x38
    int nInitArg;                           // 0x3C
    unsigned char nInitFunc;                // 0x40
    unsigned int nLowSeed;                  // 0x44
    unsigned int nHighSeed;                 // 0x48
    MissileExtra_140185890 tExtra;          // 0x4C
};

struct Unit;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nValue);   // 0x0000000140110210
void UNITS_StoreOwnerInfo(D2UnitStrc* pUnit, int nOwnerType, unsigned int dwOwnerId);   // 0x0000000140239F90
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline D2UnitStrc* FindUnit(int nUnitId, unsigned char nUnitType)
{
    if (nUnitId == -1 || nUnitType == 6)
        return nullptr;
    return reinterpret_cast<D2UnitStrc*>(GetUnit_140067470(nUnitId, nUnitType));
}

inline void MISSILE_SetCurrentFrame(D2UnitStrc* pUnit, int nFrame)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->flCurrentFrame = static_cast<float>(nFrame * 40);
}
inline void MISSILE_SetData(D2UnitStrc* pUnit, int nData)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->nData = nData;
}
inline void MISSILE_SetData2(D2UnitStrc* pUnit, int nData)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->nData2 = nData;
}
inline void SetSeed(D2SeedStrc* pSeed, unsigned int nLow, unsigned int nHigh)
{
    pSeed->nLowSeed = nLow;
    pSeed->nHighSeed = nHigh;
}
inline int* MISSILE_GetHoming(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 3 && pUnit->pMissileData)
    {
        if (pUnit->pMissileData->bHoming)
            return &pUnit->pMissileData->nHoming;
    }
    return nullptr;
}
inline void MISSILE_SetTarget(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
    if (D2MissileDataStrc* pData = pUnit && pUnit->dwUnitType == 3 ? pUnit->pMissileData : nullptr)
    {
        pData->nTargetType = pTarget->dwUnitType;
        pData->nTargetId = pTarget->dwUnitId;
    }
}

// Creates the missile a message describes (Iblis-Codex SCMD_HandleCreateMissile). Nothing here reads the fifth
// parameter; the frame leaves room for it.
// 0x0000000140185890
D2UnitStrc* SCMD_HandleCreateMissile(D2UnitStrc* pOwner, int nSkill, int nCastId, const Message_140185890* pMessage, int nUnused)
{
    D2MissileStrc tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 0x21;
    tParams.pOwner = pOwner;
    tParams.nRemoteArg = pMessage->nRemoteArg;
    tParams.bRemote = true;
    tParams.nX = pMessage->nX;
    tParams.nY = pMessage->nY;
    if (D2UnitStrc* pOrigin = FindUnit(pMessage->nOriginId, pMessage->nOriginType))
    {
        tParams.nX = UNITS_GetXPosition(pOrigin);
        tParams.nY = UNITS_GetYPosition(pOrigin);
    }

    D2UnitStrc* pTarget = nullptr;
    tParams.nTargetX = pMessage->nTargetX;
    tParams.nTargetY = pMessage->nTargetY;
    if (pMessage->nTargetId != -1 && pMessage->nTargetType != 6)
    {
        pTarget = reinterpret_cast<D2UnitStrc*>(GetUnit_140067470(pMessage->nTargetId, pMessage->nTargetType));
        if (pTarget)
        {
            tParams.nTargetX = UNITS_GetXPosition(pTarget);
            tParams.nTargetY = UNITS_GetYPosition(pTarget);
        }
        tParams.dwFlags |= 0x20;
    }

    tParams.nSkill = nSkill;
    tParams.nSkillLevel = pMessage->nSkillLevel;
    tParams.nMissile = pMessage->nMissile;
    tParams.castId = nCastId;
    tParams.nInitArg = pMessage->nInitArg;
    tParams.nInitFunc = pMessage->nInitFunc;
    tParams.tExtra = pMessage->tExtra;

    D2UnitStrc* pMissile = static_cast<D2UnitStrc*>(MISSILE_CreateClientMissile(&tParams, 0));
    if (!pMissile)
        return pMissile;

    UNITS_StoreOwnerInfo(pMissile, pMessage->nOwnerType, pMessage->dwOwnerId);
    if (pMessage->nPierce)
        STATLIST_SetUnitStat(pMissile, 328, pMessage->nPierce, 0);

    const int& nFrame = pMessage->nFrame;
    MISSILE_SetCurrentFrame(pMissile, nFrame);
    pMissile->nCurrentFramePrecise = 0;
    pMissile->nPreviousFramePrecise = 0;
    MISSILE_SetData(pMissile, pMessage->nData);
    MISSILE_SetData2(pMissile, pMessage->nData2);
    SetSeed(&pMissile->tSeed, pMessage->nLowSeed, pMessage->nHighSeed);
    if (MISSILE_GetHoming(pMissile) && pTarget)
        MISSILE_SetTarget(pMissile, pTarget);
    return pMissile;
}
