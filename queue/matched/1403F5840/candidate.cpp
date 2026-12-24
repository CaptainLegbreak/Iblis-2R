// iblis: std:c++17
#include "D2Assert.h"
#include <new>
extern "C" float ceilf(float); // 0x00000001415A72F8
struct Unit;struct StatList;struct StatRecord;struct Room;
struct Game{char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x1D];int expansion;unsigned short flags;char pad12A[0x2106];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Seed{unsigned low,high;};struct Coord{int x,y;};struct Path{unsigned short pad0,x,pad4,y;char pad8[0x18];Room*room;char pad28[0x20];unsigned flags;char pad4C[0xC];int kind;char pad5C[0xC];unsigned short collided;char pad6A[6];Unit*target;char pad78[0x28];int count;};struct StaticPath{char pad[0x10];Coord coord;};
struct MissileData{char pad[0xC];short skill,level,total,pad12;float milliseconds;char pad18[0x38];unsigned long long hits;unsigned char hasHits;};
struct Unit{int type,classId;unsigned id;int mode;MissileData*data;char pad18[0x10];Seed seed;char pad30[8];union{Path*path;StaticPath*fixed;};char pad40[0x48];StatList*stats;char pad90[0x22];unsigned short sound;char padB4[4];Unit*soundTarget;char padC0[0x28];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;int context;char pad130[0x28];Unit*next;char pad160[0x5D];unsigned char version;};
struct Record_1400DD730{char pad[0x3A];short sub;char pad3C[0xA];short hitSub;char pad48[0x10];short overlay;char pad5A[2];int param[5];int hitPar[12];char padA0[0xC];unsigned hitCalc;char padB0[8];unsigned char elements;char padB9[0x17];unsigned hitFlags;unsigned short result;char padD6[0xF6];};
struct Skill{char pad[0x70];unsigned auraFilter;char pad74[0x10];unsigned auraRange;char pad88[0x108];unsigned calc[4];};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
Unit* Server(Game*,int,int); // 0x00000001403772D0
// iblis: differs equivalent known gameplay game/unit prefixes and actualpointerresult/full3formals.
int sub_00000001403F17D0(Game*,Unit*); // 0x00000001403F17D0
// iblis: differs actual known collisionintresult andfulltwoformaltypedgameplayview.
inline int ClassId(Unit*u){if(!u)return -1;return u->classId;}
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

IAllocator_415AEB00* FOG_GetAllocator(); // 0x0000000140BB4BD0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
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
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
    DamageList damageList;
    int aFieldsBeforeAmount[7];
    int nAmount;
    int aOtherFields[3];
    int nEffectParam;
    bool bHitClassActiveSet;
    int aLaterFields[3];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");
struct D2MissileHitTable
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void* (*pfnInvoke)(void* pThis, Unit* const* ppUnit);
};
extern void* g_0000000141733878[];   // 0x0000000141733878
struct D2MissileHitCapture { Game* pGame; Unit* pMissile; D2DamageStrc* pDamage; };

struct alignas(16) D2MissileHitCallback
{
    union { unsigned char bHeap : 1; unsigned long long nValue; } tTable;
    alignas(8) unsigned char aStorage[0x408];

    D2MissileHitCallback(D2MissileHitCapture tCapture)
    {
        new (aStorage) D2MissileHitCapture(tCapture);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141733878);
    }
    ~D2MissileHitCallback()
    {
        void* pObject = Get();
        if (pObject)
        {
            (*static_cast<const D2MissileHitTable* const*>(pObject))->pfnDestroy(pObject, 0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tTable);
        }
    }
    void* Get()
    {
        return tTable.bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : this;
    }
};
void sub_00000001403EF5C0(Game* pGame, Unit* pMissile, Unit* pTarget, const D2MissileHitCallback& fnHit);   // 0x00000001403EF5C0

inline void* HitList(Unit* u)
{
    if (!u || u->type != 3)
        return nullptr;
    MissileData* pData = u->data;
    if (!pData || !pData->hasHits)
        return nullptr;
    return &pData->hits;
}
inline int CastId(Unit*u){if(!u)return -1;return u->context;}
inline void SetCastId(Unit*u,int value){if(u)u->context=value;}
void sub_00000001403EFEE0(Game*, Unit*, Unit*, Unit*, D2DamageStrc*);   // 0x00000001403EFEE0

// Every few frames the missile hurts what it finds, each unit once per entry of its hit list.
// 0x00000001403F5840
int sub_00000001403F5840(Game* pGame, Unit* pMissile, int nFrames)
{
    if (nFrames <= 0)
        return 2;
    if (!HitList(pMissile))
        return sub_00000001403F17D0(pGame, pMissile);
    const Record_1400DD730* pMissilesTxt = sub_00000001400DD730(pGame->version, ClassId(pMissile));
    if (!pMissilesTxt)
        return 2;
    Unit* pOwner = Owner(pGame, pMissile);
    if (Elapsed(pMissile) % nFrames == 0)
    {
        D2DamageStrc tDamage;
        // the second argument is never read and the link removed it, so its value here is not known (1.14d passes the owner)
        sub_00000001403EFEE0(pGame, nullptr, pMissile, nullptr, &tDamage);
        tDamage.dwHitFlags |= pMissilesTxt->hitFlags;
        tDamage.wResultFlags |= pMissilesTxt->result;
        int nPrevious = 0;
        if (pOwner)
        {
            nPrevious = CastId(pOwner);
            SetCastId(pOwner, CastId(pMissile));
        }
        sub_00000001403EF5C0(pGame, pMissile, nullptr, D2MissileHitCallback(D2MissileHitCapture{ pGame, pMissile, &tDamage }));
        if (pOwner)
            SetCastId(pOwner, nPrevious);
    }
    return sub_00000001403F17D0(pGame, pMissile);
}
