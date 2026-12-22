#include <cstring>
#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};
struct DynamicPath;struct StaticPath;
struct Unit{int type,classId,id;char padC[0x2C];union{DynamicPath* path;StaticPath* stationary;};char pad40[0xA8];int ownerType,ownerId;char padF0[0x38];unsigned flagsEx;int context;};
struct Skill{char pad[0x68];short serverMissile;char pad6A[0xFC];short overlay;char pad168[0x28];int calc[3];};
void* GetSkill(unsigned char,int); // 0x000000014006CD90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Tables{char pad[0x1158];void* missiles;unsigned long long missileCount;char pad1168[0x100];unsigned long long overlayCount;};
struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs source-known typed missile/overlay table prefix, actual slot ABI retained.
inline Tables* DataTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline int OverlayCount(unsigned char v){return static_cast<int>(DataTables(v)->overlayCount);}
// Actual complete180-byte damage/list/callback model from independently EQUAL454660; shared ordinary gameplay record and real05F1C0 cleanup retained.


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
    int fields08[4];int physical;int fields1C[9];
    DamageList damageList;
    int field118;int freezeLength;int fields120[9];unsigned hitClass;unsigned char classActive;char fields149[0xF];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

void Overlay(void*,int); // 0x0000000140281300
void SUNITDMG_ExecuteEvents(Game*,Unit*,Unit*,int,D2DamageStrc*); // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(Game*,Unit*,Unit*,D2DamageStrc*); // 0x000000014039A0C0
void RollElements(Unit*,D2DamageStrc*,int,int); // 0x00000001403B5C20
// Actual primarySkillSor1497/005CAD40 ShiverArmor, anchored index3. Real damage/callback cleanup and all physical args retained; current context8 publication/restoration.
// 0x0000000140447430
int sub_0000000140447430(Game*game,int event,Unit*attacker,Unit*unit,D2DamageStrc*incoming,int skill,int level,int context){if(!attacker||!unit)return 0;const int type=unit->type;const int player=0;
// non-original: explicit DWORD equality retains the observed separate player/monster guards without changing accepted types.
if(std::memcmp(&type,&player,sizeof(type))!=0&&type!=1)return 0;int useLevel=level;// non-original: one volatile-qualified read of the stable incoming stack parameter models the observed post-guard snapshot. The parameter remains unchanged.
const int skillId=*static_cast<volatile const int*>(&skill);auto row=(const Skill*)GetSkill(game->version,skillId);if(!row)return 0;if(useLevel<0)useLevel=1;D2DamageStrc damage{};RollElements(attacker,&damage,skillId,useLevel);damage.classActive=1;damage.hitClass|=0xD;damage.wResultFlags=0x4021;int old=attacker->context;attacker->context=context;SUNITDMG_ExecuteEvents(game,attacker,unit,1,&damage);SUNITDMG_ExecuteMissileDamage(game,attacker,unit,&damage);attacker->context=old;if(row->overlay>=0&&row->overlay<OverlayCount(game->version))Overlay(unit,row->overlay);return 1;}
