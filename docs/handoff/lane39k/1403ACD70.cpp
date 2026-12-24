// 2r-l39k: best source for 0x1403ACD70, compiled on build 95032 (another version of the function there); only the addresses were moved.
// iblis: std:c++17
#include "D2Assert.h"
#include <new>
extern "C" float ceilf(float); // 0x0000000141518C38
struct Unit;struct StatList;
struct Coords { int nX, nY; };
struct Spec { union { Coords tPoint; struct { int nX, nY; }; struct { int nId, nType; }; }; unsigned char nFormat; };
struct HitSpec { union { struct { int nX, nY; unsigned char nFormat; }; Spec tSpec; }; unsigned char nRange, nFlags; unsigned short nMask; HitSpec() : nX(0), nY(0), nFormat(0), nRange(0), nFlags(0), nMask(0) {} };
struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x38];HitSpec hits;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400C5F30{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[8];unsigned char elements;char padB9[0x17];unsigned hitFlags;unsigned short result;char padD6[0x87];unsigned char period;};
struct Skill{char pad[0x70];unsigned auraFilter;char pad74[0x10];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
void* GetSkill(unsigned char,int); // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Unit* Server(Game*,int,int); // 0x000000014032BC80
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_0000000140399200(Game*,Unit*); // 0x0000000140399200
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
inline unsigned ClassId(Unit*u){if(!u)return 0xFFFFFFFF;return u->classId;}
inline int SkillId(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3){auto data=u->data;if(!data)return 0;return data->level;}return 0;}
inline int Frames(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;return(int)ceilf(data->milliseconds/40.0f);}return 0;}
inline int Elapsed(const Unit*u){if(u&&u->type==3){const auto*data=u->data;if(!data)return 0;const int frames=Frames(u);return data->total-frames;}return 0;}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return Server(g,u->ownerType,u->ownerId);}

struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// The units a search found: 78 in place, more on the heap; the top bit of the capacity is set while the storage is not owned.
struct UnitList
{
    Unit** pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    Unit* aInline[78];

    UnitList() : pData(aInline), nSize(0), nCapacity(0x8000000000000000ull | 78) {}
    ~UnitList()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    Unit** begin() { return pData; }
    Unit** end() { return pData + nSize; }
};
struct D2MissileHitTable
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void* (*pfnInvoke)(void* pThis, Unit* const* ppUnit);
};
extern void* g_000000014163C0C0[];   // 0x000000014163C0C0
struct FindCapture { Unit** ppFound; };

struct alignas(16) D2MissileHitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    alignas(8) unsigned char aStorage[0x408];

    D2MissileHitCallback(FindCapture tCapture)
    {
        new (aStorage) FindCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_000000014163C0C0);
    }
    ~D2MissileHitCallback()
    {
        void* pObject = Get();
        if (pObject)
        {
            (*static_cast<const D2MissileHitTable* const*>(pObject))->pfnDestroy(pObject, 0);
            sub_000000014005EF70((Tagged14005F1C0*)&tTable);
        }
    }
    void operator()(Unit* pUnit) const
    {
        void* pObject = const_cast<D2MissileHitCallback*>(this)->Get();
        (*static_cast<const D2MissileHitTable* const*>(pObject))->pfnInvoke(pObject, &pUnit);
    }
    void* Get()
    {
        return tTable.bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : this;
    }
};

struct Spec_140396F30;
void* sub_0000000140396F30(void* pOwner, const Spec_140396F30* pSpec);   // 0x0000000140396F30
int sub_0000000140294080(Unit* pMissile, Unit* pOwner);   // 0x0000000140294080
struct HitFilter { int nSize; unsigned int nMask; unsigned int nFlags; };
bool sub_00000001402268A0(unsigned char nVersion, Unit* pMissile, int nX, int nY, const HitFilter& tFilter, const D2MissileHitCallback& fnFound);   // 0x00000001402268A0
int sub_0000000140360FF0(Unit* pUnit, void* pTarget, int nFlags);   // 0x0000000140360FF0
// iblis: differs the verified body hands on the result of 0x140360AC0, which this caller tests

inline HitSpec* HitList(Unit* u)
{
    if (!u || u->type != 3)
        return nullptr;
    MissileData* pData = u->data;
    if (!pData || !pData->hits.nFormat)
        return nullptr;
    return &pData->hits;
}
inline int CastId(Unit*u){if(!u)return -1;return u->context;}
inline void SetCastId(Unit*u,int value){if(u)u->context=value;}


struct DrlgLevel { char pad000[0x1F8]; int nLevelId; };
struct DrlgRoom { char pad00[0x90]; DrlgLevel* pLevel; };
struct Room { char pad00[0x18]; DrlgRoom* pDrlgRoom; };
Room* UNITS_GetRoom(Unit* pUnit);   // 0x0000000140237CA0

inline int X(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){switch(u->type){case 2:case 4:case 5:return u->fixed->coord.y;default:if(u->path)return u->path->y;return 0;}}

// 0x0000000140293FE0
static __declspec(noinline) Coords sub_0000000140293FE0(const Spec* pSpec, Unit* pUnit)
{
    Coords tCoords = { 0, 0 };
    switch (pSpec->nFormat)
    {
    case 1:
        tCoords = Coords{ pSpec->nX, pSpec->nY };
        break;
    case 2:
        tCoords = Coords{ X(pUnit), Y(pUnit) };
        break;
    }
    return tCoords;
}

inline bool DUNGEON_IsTownLevel(int nLevelId)
{
    switch (nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return true;
    }
    return false;
}

__forceinline bool UNITS_IsInTown(Unit* pUnit)
{
    Room* pRoom = UNITS_GetRoom(pUnit);
    return !pRoom || DUNGEON_IsTownLevel(pRoom->pDrlgRoom->pLevel->nLevelId);
}

__forceinline int Dead(Unit* u)
{
    if (!u)
        return 1;
    if (u->flags & 0x10000)
        return 1;
    switch (u->type)
    {
    case 0:
        if (u->mode == 0 || u->mode == 17)
            return 1;
        return 0;
    case 1:
        if (u->mode == 0 || u->mode == 12)
            return 1;
        return 0;
    }
    if (u->flagsEx & 0x4000000)
        return 1;
    return 0;
}

inline Spec UnitSpec(const Unit* u)
{
    Spec tSpec;
    tSpec.tPoint = Coords{ (int)u->id, u->type };
    tSpec.nFormat = 2;
    return tSpec;
}

__forceinline void SetHits(Unit* u, const HitSpec& tHits)
{
    if (u->type == 3 && u->data)
        u->data->hits = tHits;
}

__forceinline bool ClearHits(Unit* const& u)
{
    SetHits(u, HitSpec());
    return true;
}

inline unsigned int DistSquare(const Coords& tA, const Coords& tB)
{
    const int nX = tA.nX - tB.nX;
    const int nY = tA.nY - tB.nY;
    return nX * nX + nY * nY;
}
inline unsigned int DistSquare2(const Coords& tA, const Coords& tB)
{
    return (tA.nX - tB.nX) * (tA.nX - tB.nX) + (tA.nY - tB.nY) * (tA.nY - tB.nY);
}
inline unsigned int DistSquareV(Coords tA, Coords tB)
{
    const int nX = tA.nX - tB.nX;
    const int nY = tA.nY - tB.nY;
    return nX * nX + nY * nY;
}

inline bool IsFar(const Coords& tA, const Coords& tB, const unsigned char& nRange)
{
    const int nX = tB.nX - tA.nX;
    const int nY = tB.nY - tA.nY;
    return (unsigned int)(nX * nX + nY * nY) > (unsigned int)(nRange * nRange);
}

inline int Square(int n) { return n * n; }

__forceinline bool UpdateHits(Game* pGame, Unit* pMissile, HitSpec* pHits)
{
    const Spec tSelf = UnitSpec(pMissile);
    Unit* pAnchor = static_cast<Unit*>(sub_0000000140396F30(pGame, reinterpret_cast<const Spec_140396F30*>(pHits)));
    if (UNITS_IsInTown(pMissile))
        return ClearHits(pMissile);
    if (pHits->nFormat == 2 && (!pAnchor || UNITS_IsInTown(pAnchor)))
        return ClearHits(pMissile);
    if (pHits->nFlags & 2)
    {
        if (pMissile->type != 3 && Dead(pMissile))
            return ClearHits(pMissile);
        if (pHits->nFormat == 2 && (!pAnchor || (pAnchor->type != 3 && Dead(pAnchor))))
            return ClearHits(pMissile);
    }
    const Coords tFrom = sub_0000000140293FE0(&tSelf, pMissile);
    const Coords tTo = sub_0000000140293FE0(&pHits->tSpec, pAnchor);
    auto fnDistance = [&]()
    {
        for (int nOnce = 1; nOnce; --nOnce) {}
        const unsigned int nX = tTo.nX - tFrom.nX;
        const unsigned int nY = tTo.nY - tFrom.nY;
        return (unsigned int)(nX * nX + nY * nY);
    };
    if (fnDistance() > (unsigned int)(pHits->nRange * pHits->nRange))
        return ClearHits(pMissile);
    if (pHits->nFlags & 4)
    {
        if (pMissile->flagsEx & 0x2000000)
            return ClearHits(pMissile);
        if (pHits->nFormat == 2 && (!pAnchor || (pAnchor->flagsEx & 0x2000000)))
            return ClearHits(pMissile);
    }
    const unsigned short nMask = pHits->nMask;
    if (nMask && Elapsed(pMissile) % 5 == 0)
    {
        HitFilter tFilter;
        tFilter.nMask = nMask;
        tFilter.nFlags = 0;
        tFilter.nSize = sub_0000000140294080(pMissile, Owner(pGame, pMissile));
        Unit* pFound = nullptr;
        if (sub_00000001402268A0(pGame->version, pMissile, tTo.nX, tTo.nY, tFilter, D2MissileHitCallback(FindCapture{ &pFound })))
            return ClearHits(pMissile);
    }
    return false;
}


// Ends the missile's hit specification once what binds it to its anchor no longer holds; says whether it did.
// 0x00000001403ACD70
bool sub_00000001403ACD70(Game* pGame, Unit* pMissile)
{
    HitSpec* pHits = HitList(pMissile);
    if (!pHits)
        return false;
    return UpdateHits(pGame, pMissile, pHits);
}
