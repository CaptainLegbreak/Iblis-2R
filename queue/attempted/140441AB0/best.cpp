#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2ActiveRoomStrc;
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xB10];
    unsigned int aStateFlags[8];            // 0xB30
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x20
    char unk0x28[0x30];
    int nMissilePattern;                 // 0x58
    char unk0x5C[0xC];
    unsigned short nCollided;          // 0x68
    char unk0x6A[0x36];
    int bCollisionValid;                    // 0xA0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x30];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x40[0x48];
    D2StatListStrc* stats;            // 0x088
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2MonStatsTxt
{
    char unk0x00[0x3C];
    unsigned char nFlags;                   // 0x3C
};
struct D2AiTickParamStrc
{
    char unk0x00[0x28];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2ObjectsTxt
{
    char unk0x000[0x12D];
    unsigned char nIsDoor;                  // 0x12D
};
struct D2AiFindArgsStrc
{
    D2UnitStrc* pResult;                    // 0x00
    char unk0x08[0x10];
    int nDistance;                          // 0x18
    char unk0x1C[0x54];
};
struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStateCount;                        // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct D2TxtRecord_000000014029C050;
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char nVersion, unsigned int nClassId);   // 0x000000014029C050
unsigned short sub_00000001402AC370(D2ActiveRoomStrc* pRoom, int nX, int nY, int nPattern, int nMask);   // 0x00000001402AC370
int sub_00000001402845F0(D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x00000001402845F0
void sub_00000001403EC520(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pObject);   // 0x00000001403EC520
void sub_0000000140414A50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pContext, void* pfnCallback, int nFlag);   // 0x0000000140414A50
void sub_000000014042C5B0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nDelay);   // 0x000000014042C5B0
int sub_00000001404418E0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam);   // 0x00000001404418E0

const int g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x000000014165ABB0
const int g_dwInvBitMasks[32]={0xfffffffeu,0xfffffffdu,0xfffffffbu,0xfffffff7u,0xffffffefu,0xffffffdfu,0xffffffbfu,0xffffff7fu,0xfffffeffu,0xfffffdffu,0xfffffbffu,0xfffff7ffu,0xffffefffu,0xffffdfffu,0xffffbfffu,0xffff7fffu,0xfffeffffu,0xfffdffffu,0xfffbffffu,0xfff7ffffu,0xffefffffu,0xffdfffffu,0xffbfffffu,0xff7fffffu,0xfeffffffu,0xfdffffffu,0xfbffffffu,0xf7ffffffu,0xefffffffu,0xdfffffffu,0xbfffffffu,0x7fffffffu}; // 0x000000014165AC60

inline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState >= DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nStateCount)
        return false;
    D2StatListStrc* stats = pUnit->stats;
    if (!stats || stats->dwFlags >= 0)
        return false;
    return (stats->aStateFlags[nState >> 5] & g_dwBitMasks[nState & 31]) != 0;
}

inline unsigned short PATH_GetCollisionMask(D2DynamicPathStrc* pPath)
{
    if (!pPath->bCollisionValid)
        pPath->nCollided = sub_00000001402AC370(pPath->pRoom, pPath->wPosX, pPath->wPosY, pPath->nMissilePattern, 0x7FFF);
    return pPath->nCollided;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline int AITHINK_OpenDoor(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (!(pAiTickParam->pMonstatsTxt->nFlags & 8))
        return 0;
    if (!(PATH_GetCollisionMask(UNITS_GetDynamicPath(pUnit)) & 0x800))
        return 0;
    D2AiFindArgsStrc tArgs;
    tArgs.pResult = nullptr;
    tArgs.nDistance = 9;
    sub_0000000140414A50(pGame, pUnit, &tArgs, nullptr, 7);
    D2UnitStrc* pObject = tArgs.pResult;
    if (pObject && reinterpret_cast<D2ObjectsTxt*>(sub_000000014029C050(pGame->nItemsTxtVersion, pObject->dwClassId))->nIsDoor)
    {
        if (sub_00000001402845F0(pUnit, pObject))
            sub_00000001403EC520(pGame, pUnit, pObject);
        sub_000000014042C5B0(pGame, pUnit, 5);
        return 1;
    }
    return 0;
}

// Common start of a monster's thinking: waits while stunned, and opens the door that blocks its way.
// 0x0000000140441AB0
int sub_0000000140441AB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2AiTickParamStrc* pAiTickParam)
{
    if (STATES_CheckState(pUnit, 21))
    {
        sub_000000014042C5B0(pGame, pUnit, 3);
        return 1;
    }
    if (AITHINK_OpenDoor(pGame, pUnit, pAiTickParam))
        return 1;
    if (sub_00000001404418E0(pGame, pUnit, pAiTickParam))
        return 1;
    return 0;
}
