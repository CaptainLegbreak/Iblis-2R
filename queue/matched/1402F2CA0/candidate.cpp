// The player walks towards a unit with a skill: a 0xD6-byte client message with the unit, where it stands and the path the
// client found. The checks return 3 for a wrong size, 2 for a unit type that does not exist.
#include <cstring>
#include "D2Assert.h"

struct D2GameStrc;
struct Point_1402F2CA0
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
// The path a client sent, kept in the unit's path.
struct ClientPath_1402F2CA0
{
    int nTarget;                            // 0x00
    int aPoints[50];                        // 0x04
    unsigned char nPoints;                  // 0xCC
    bool bUse;                              // 0xCD
};
struct D2DynamicPathStrc
{
    char aUnk000[0x2B4];
    ClientPath_1402F2CA0 tClientPath;       // 0x2B4
};
struct D2UnitStrc_1402F3E50
{
    int dwUnitType;                         // 0x00
    char aUnk04[0x34];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
};
#pragma pack(push, 1)
struct Packet_1402F2CA0
{
    unsigned char nId;                      // 0x00
    unsigned int nType;                     // 0x01
    int nGUID;                              // 0x05
    unsigned short nX;                      // 0x09
    unsigned short nY;                      // 0x0B
    unsigned char nPathLen;                 // 0x0D
    int aPath[50];                          // 0x0E
};
#pragma pack(pop)
int sub_00000001402F2270(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nFirst, int nSecond, int nDistance);   // 0x00000001402F2270
// iblis: differs the caller still sets up a fifth argument that the link dropped (reviewed table entry); the other callers are declared without it
void sub_00000001402D4C00(D2GameStrc* pGame, int nGUID);   // 0x00000001402D4C00
// iblis: differs the two last parameters are never set at this call; the unit declares what the call shows
int sub_00000001402F2500(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, int nX, int nY);   // 0x00000001402F2500
// iblis: differs declared with the types this caller passes
void sub_00000001402EFF00(D2UnitStrc_1402F3E50* pUnit);   // 0x00000001402EFF00
// iblis: differs declared with the types this caller passes
void sub_000000014075F490(const char* szPrefix, const char* szFormat, ...);   // 0x000000014075F490

static __forceinline int CheckSize(int nSize, int nExpected)
{
    if (nExpected != nSize)
        return 3;
    return 0;
}
static __forceinline int CheckType(unsigned int nType)
{
    if (nType >= 6)
        return 2;
    return 0;
}
static __forceinline int StoreTarget(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, unsigned int nType, int nGUID, int* pType, int* pGUID)
{
    int nResult = CheckType(nType);
    if (nResult)
        return nResult;
    nResult = sub_00000001402F2270(pGame, pUnit, nType, nGUID, 50);
    if (nResult)
        return nResult;
    *pType = nType;
    *pGUID = nGUID;
    return 0;
}
static __forceinline int ReadTarget(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, Packet_1402F2CA0* pPacket, int nSize, int* pType, int* pGUID, unsigned short* pX, unsigned short* pY)
{
    *pType = 0;
    *pGUID = 0;
    int nResult = CheckSize(nSize, 0xD6);
    if (nResult)
        return nResult;
    const struct { unsigned int nType; int nGUID; } tTarget = { pPacket->nType, pPacket->nGUID };
    *pX = pPacket->nX;
    *pY = pPacket->nY;
    return StoreTarget(pGame, pUnit, tTarget.nType, tTarget.nGUID, pType, pGUID);
}
static __forceinline int ReadPath(Packet_1402F2CA0* pPacket, int nSize, ClientPath_1402F2CA0* pPath)
{
    const int nResult = CheckSize(nSize, 0xD6);
    if (nResult)
        return nResult;
    if (pPacket->nPathLen > 50)
    {
        sub_000000014075F490("MSGC", "bPathLen too long: %d", pPacket->nPathLen);
        return 3;
    }
    const unsigned char nPoints = pPacket->nPathLen;
    pPath->nPoints = nPoints;
    if (nPoints > 0)
    {
        pPath->bUse = true;
        memcpy(pPath->aPoints, pPacket->aPath, static_cast<unsigned long long>(static_cast<unsigned int>(nPoints)) << 2);
    }
    else
        pPath->bUse = false;
    Point_1402F2CA0 tTarget;
    tTarget.nX = pPacket->nX;
    tTarget.nY = pPacket->nY;
    pPath->nTarget = *reinterpret_cast<int*>(&tTarget);
    return 0;
}
static __forceinline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc_1402F3E50* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

// 0x00000001402F2CA0
int sub_00000001402F2CA0(D2GameStrc* pGame, D2UnitStrc_1402F3E50* pUnit, Packet_1402F2CA0* pPacket, int nSize, void* pUnused, int* pType, int* pGUID)
{
    unsigned short nX;
    unsigned short nY;
    int nResult = ReadTarget(pGame, pUnit, pPacket, nSize, pType, pGUID, &nX, &nY);
    if (nResult)
        return nResult;
    D2DynamicPathStrc* pUnitPath = UNITS_GetDynamicPath(pUnit);
    // non-original: read through a reference, which gives the original's register choice
    D2DynamicPathStrc*& pPath = pUnitPath;
    ReadPath(pPacket, nSize, &pPath->tClientPath);
    if (*pType == 4)
        sub_00000001402D4C00(pGame, *pGUID);
    const int nCheck = sub_00000001402F2500(pGame, pUnit, nX, nY);
    if (nCheck == 1 || nCheck == 2)
    {
        if (nCheck == 1)
            sub_00000001402EFF00(pUnit);
        nResult = 1;
        pPath->tClientPath.bUse = false;
    }
    return nResult;
}
