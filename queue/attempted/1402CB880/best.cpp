#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;
struct D2ActiveRoomStrc;
struct Unit357E70;

struct D2ClientStrc
{
    char unk0x00[0x18];
    unsigned long long nAccountId;          // 0x18
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2AiControlStrc
{
    char unk0x00[0x60];
    D2GameStrc* pGame;                      // 0x60
    int nOwnerId;                           // 0x68
    int nOwnerType;                         // 0x6C
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nPage;                    // 0x55
};
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short nPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short nPosY;                   // 0x06
};
struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nPosX;                              // 0x10
    int nPosY;                              // 0x14
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    union
    {
        D2PlayerDataStrc* pPlayerData;      // 0x10
        D2MonsterDataStrc* pMonsterData;    // 0x10
        D2ItemDataStrc* pItemData;          // 0x10
    };
    char unk0x18[0x20];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char unk0x40[0x118];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct ItemPlace_1402E24B0
{
    int nClassId;                           // 0x00
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    unsigned char nMode;                    // 0x08
    unsigned char aUnk09[3];
    unsigned int dwFlags;                   // 0x0C
    unsigned char nPage;                    // 0x10
    unsigned char nBodyLoc;                 // 0x11
    unsigned char aUnk12[2];
    int nSocketed;                          // 0x14
};
// Where an item is.
struct Position
{
    int type;                               // 0x00
    int location;                           // 0x04
    unsigned short x;                       // 0x08
    unsigned short y;                       // 0x0A
    int mode;                               // 0x0C

    bool operator==(const Position& o) const { return type == o.type && mode == o.mode && location == o.location && x == o.x && y == o.y; }
};
Position* sub_0000000140243430(Position* pObject);   // 0x0000000140243430
typedef unsigned long long SZ; typedef unsigned long long U; typedef long long L; typedef const unsigned char* P;


struct PositionSlot : Position
{
    PositionSlot() { sub_0000000140243430(this); }
};

struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__declspec(noalias) int sub_00000001402328B0(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_1402E24B0* pPlace, int nVersion);   // 0x00000001402328B0
__declspec(noalias) D2UnitStrc* sub_00000001402E24B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 ItemPlace_1402E24B0* pPlace, int* pSize, int nVersion);   // 0x00000001402E24B0
int sub_00000001402C88D0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pItem, D2UnitStrc* pParent, int nVersion);   // 0x00000001402C88D0
__declspec(noalias) int sub_00000001402C8180(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc** ppItem, D2UnitStrc** ppParent);   // 0x00000001402C8180
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
D2UnitStrc* sub_000000014022C850(D2UnitStrc* pItem, int nIndex);   // 0x000000014022C850
__declspec(noalias) bool sub_00000001402D8700(Unit357E70* pUnit, void* p2, void* pPosition, void* p4, void* pItemId, unsigned long long n6, unsigned long long n7, bool b8);   // 0x00000001402D8700
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_000000014075F490(const char* szLogName, const char* szFormat, ...);   // 0x000000014075F490
__declspec(noalias) bool sub_00000001402D13C0(void* pUnit, Unit357E70* pPosition, void* pItemId, int nCount, bool bFlag);   // 0x00000001402D13C0
extern "C" [[noreturn]] void __cdecl abort(void);

inline bool Grid(Position* p) {if(p->type==0 && p->mode==0 && p->x<16 && p->y<16)return true;return false;}
inline bool Low(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=1 && p->mode<=10) && p->y==0 && p->x==p->mode)return true;return false;}
inline bool High(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=11 && p->mode<=12) && p->y==0 && p->x==p->mode)return true;return false;}
// 0x0000000140243450
static __declspec(noinline) bool sub_0000000140243450(Position* p) {
 if(p->type==4) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x==0)return true;
  return false;
 }
 if(p->type==2) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x<16)return true;
  return false;
 }
 if(p->location==0)return Grid(p);
 if(p->location==3)return Grid(p);
 if(p->location==4)return Grid(p);
 if(p->mode<11)return Low(p);
 return High(p);
}

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nPage;
    }
    return 0xFF;
}
inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->nBodyLoc : 0;
}
inline int PATH_GetX(D2DynamicPathStrc* p) { if (p) return p->nPosX; return 0; }
inline int PATH_GetX2(D2DynamicPathStrc* p) { return p ? p->nPosX : 0; }
inline int PATH_GetY(D2DynamicPathStrc* p) { if (p) return p->nPosY; return 0; }
inline int PATH_GetY2(D2DynamicPathStrc* p) { return p ? p->nPosY : 0; }
inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosX;
    default:
        if (pUnit->pDynamicPath) return pUnit->pDynamicPath->nPosX; return 0;
    }
}
inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nPosY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->nPosY : 0;
    }
}
__forceinline void GetPos(D2UnitStrc* pItem, Position* p) { p->type = pItem->mode; p->location = ITEMS_GetInvPage(pItem); p->x = (unsigned short)UNITS_GetXPosition(pItem); p->y = (unsigned short)UNITS_GetYPosition(pItem); p->mode = ITEMS_GetBodyLoc(pItem); }
#define POS(n, u) Position n; GetPos(u, &n)
inline bool ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    return pItem->dwUnitType == 4 && pItem->pItemData && (pItem->pItemData->dwItemFlags & nFlag);
}
inline D2UnitStrc* AI_GetOwner(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
        return nullptr;
    D2AiControlStrc* pAiControl = pUnit->pMonsterData->pAiControl;
    if (!pAiControl || !pAiControl->pGame)
        return nullptr;
    return sub_000000014032BC80(pAiControl->pGame, pAiControl->nOwnerType, pAiControl->nOwnerId);
}
inline D2ClientStrc* AI_GetOwnerClient(D2UnitStrc* pUnit)
{
    D2UnitStrc* pOwner = AI_GetOwner(pUnit);
    if (!pOwner || pOwner->dwUnitType != 0)
        return nullptr;
    return pOwner->pPlayerData->pClient;
}
inline D2ClientStrc* PLAYER_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}
inline D2ClientStrc* SUNIT_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (pUnit->dwUnitType == 1)
    {
        return PLAYER_GetClient(AI_GetOwner(pUnit));
    }
    if (pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}
template <class T>
inline T* Find(T* pFirst, T* pEnd, const T& tValue)
{
    for (; pFirst != pEnd; ++pFirst)
    {
        if (*pFirst == tValue)
            break;
    }
    return pFirst;
}

inline int Left(const unsigned char* pStart, int nSize, const unsigned char* p) { return (int)(nSize - (p - pStart)); }
inline int Left2(const unsigned char* pStart, long long nSize, const unsigned char* p) { return (int)(nSize - (p - pStart)); }
inline int Left3(const unsigned char* pStart, int nSize, const unsigned char* p) { const unsigned char* pEnd = pStart + nSize; return (int)(pEnd - p); }
inline int Left4(const unsigned char* pStart, int nSize, const unsigned char* p) { int nUsed = (int)(p - pStart); return nSize - nUsed; }
inline long long Left5(const unsigned char* pStart, int nSize, const unsigned char* p) { return nSize - (p - pStart); }
inline int Lft(const unsigned char* pStart, int nSize, const unsigned char* p) { return nSize - (int)(p - pStart); }
inline int Lft2(int nSize, const unsigned char* const& pStart, const unsigned char* const& p) { return nSize - (int)(p - pStart); }
inline unsigned long long Lft3(const unsigned char* pStart, unsigned long long nSize, const unsigned char* p) { return nSize - (p - pStart); }
#define LEFT(n, p, d) ((unsigned)(n) - (unsigned)((p) - (d)))
__forceinline int Left(const unsigned char* pData, const unsigned char* p, int nSize) { return nSize - static_cast<int>(p - pData); }
// Reads the list of items in a saved game: makes each item with what is in its sockets and gives it to the owner. Items
// that find no room are put in once more at the end. Returns 0, or 14 for a list that can't be read.
#define LFT (L)((P)pData + nSize - p)
// 0x00000001402CB880
int sub_00000001402CB880(D2GameStrc* pGame, D2UnitStrc* pOwner, const unsigned char* p, int nVersion, SZ nSize, int bPlace, int* pRead)
{
     const unsigned char* const pData = p; 
    

    if (*reinterpret_cast<const unsigned short*>(p) != 0x4D4A)
        return 14;
    const int nItems = *reinterpret_cast<const unsigned short*>(p + 2);
    
    p += 4;
    PositionSlot aPositions[12];
    int aItemIds[12];
    unsigned long long nWaiting = 0;
    for (int i = 0; i < nItems; ++i)
    {
        int nResult = 0;
        long long nLeft = LFT;
        ItemPlace_1402E24B0 tPlace;
        sub_00000001402328B0(pGame->nItemsTxtVersion, p, (int)nLeft, 1, &tPlace, nVersion);
        if (tPlace.nClassId == -1)
            return 14;
        DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
        int nItemSize;
        D2UnitStrc* pParent;
        D2UnitStrc* pItem = sub_00000001402E24B0(pGame, nullptr, p, (int)nLeft, 0, &tPlace, &nItemSize, nVersion);
        if (!pItem && nItemSize <= 0)
            return 14;
        p += nItemSize;
        if (pItem)
        {
            if (bPlace)
                nResult = sub_00000001402C88D0(pGame, pOwner, pItem, nullptr, nVersion);
            else
            {
                pParent = nullptr;
                nResult = sub_00000001402C8180(pGame, pOwner, &pItem, &pParent);
            }
        }
        const int nSocketed = tPlace.nSocketed;
        pParent = pItem;
        if (nResult != 0 && nResult != 0x1C)
        {
            if (pItem)
                Remove(pGame, pItem);
            pItem = nullptr;
            pParent = nullptr;
        }
        for (int j = 0; j < nSocketed; ++j)
        {
            nLeft = LFT;
            sub_00000001402328B0(pGame->nItemsTxtVersion, p, (int)nLeft, 1, &tPlace, nVersion);
            pItem = sub_00000001402E24B0(pGame, nullptr, p, (int)nLeft, 0, &tPlace, &nItemSize, nVersion);
            if (!pItem && nItemSize <= 0)
                return 14;
            p += nItemSize;
            if (!pParent)
            {
                if (pItem)
                {
                    Remove(pGame, pItem);
                    pItem = nullptr;
                }
            }
            else if (pItem)
            {
                if (bPlace)
                    nResult = sub_00000001402C88D0(pGame, pOwner, pItem, pParent, nVersion);
                else
                    nResult = sub_00000001402C8180(pGame, pOwner, &pItem, &pParent);
            }
        }
        if (pParent && ITEMS_CheckItemFlag(pParent, 0x4000000) && !sub_000000014022C850(pParent, 0))
        {
            POS(tPosition, pParent);
            int nItemId = pParent->id;
            if (!sub_00000001402D8700(reinterpret_cast<Unit357E70*>(pOwner), nullptr, &tPosition, nullptr, &nItemId, 0, 1, true))
                abort();
            sub_00000001402E4020(pGame, pParent);
            pItem = nullptr;
            D2ClientStrc* pClient = SUNIT_GetClient(pOwner);
            if (pClient)
                sub_000000014075F490("ITEM", "03662289-16C3-4080-B4B9-AD13AC8182ED Game Account Id: %llu, NameId: %04X", pClient->nAccountId, 0xFFFF);
        }
        if (nResult == 0x1C && pItem)
        {
            POS(tPosition, pItem);
            Position* pEnd = aPositions + nWaiting;
            if (sub_0000000140243450(&tPosition) && tPosition.x >= 4)
            {
                if (Find<Position>(aPositions, pEnd, tPosition) == pEnd)
                {
                    aItemIds[nWaiting] = pItem->id;
                    static_cast<Position&>(aPositions[nWaiting++]) = tPosition;
                }
            }
        }
    }
    for (unsigned long long i = 0; i < nWaiting; ++i)
    {
        if (!sub_00000001402D13C0(pOwner, reinterpret_cast<Unit357E70*>(&aPositions[i]), &aItemIds[i], 1, false))
            Remove(pGame, SUNIT_GetServerUnit(pGame, 4, aItemIds[i]));
    }
    if (pRead)
        *pRead = (int)(p - (P)pData);
    return 0;
}
