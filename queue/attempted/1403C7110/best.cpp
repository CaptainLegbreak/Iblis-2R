// Ported from D2R 93847 0x000000014051EAD0 by tools/port93847.py (pair: compiled-similar, high). The 93847 comments below are kept.
// Damage context uses the same layout as the verified Warlock hit routines.
// DATATBLS_ApplyRatio is adapted from D2MOO, MonsterTbls.cpp (MIT).
struct D2UnitStrc;
struct D2GameStrc;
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
    int fields08[6];
    int fireDamage;
    int fields24[7];
    DamageList damageList;
    int fields118[11];
    int hitClass;
    int fields148[4];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

struct D2UnitStrc{char pad[0x124];unsigned flags,flagsEx;int context;};
struct D2GameStrc{char pad[0x16C];int contextCounter;};
int EffectiveStat(D2UnitStrc*,int,unsigned short); // 0x0000000140254600
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x000000014039A0C0
void SUNITDMG_ExecuteEvents(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,D2DamageStrc*); // 0x0000000140398940
// Non-original named scope models the observed ordinary D2R per-hit context publication/restoration, not a claim about original class identity. Counter16C and attackercontext12C are real inline gameplay fields.
inline int NextContext(D2GameStrc* game){if(!game)return -1;int old=game->contextCounter;int next=old==0x7FFFFFFE?1:old+1;game->contextCounter=next;return next;}
struct HitContextScope{D2UnitStrc*unit;int old;HitContextScope(D2GameStrc*g,D2UnitStrc*u):unit(u),old(u->context){u->context=NextContext(g);}~HitContextScope(){unit->context=old;}};
// Actual primary Codex SkillItem.cpp416/005BF7D0 SKILLITEM_EventFunc11_ApplyFireDamage; packed stat/layer input, targetflag4, fire<<8,result4021,class2D all corroborate current body. False BloodOath similarity rejected.
// 0x00000001403C7110
int sub_00000001403C7110(D2GameStrc* game,int event,D2UnitStrc* attacker,D2UnitStrc* target,D2DamageStrc* original,int packed,int level){if(!attacker||!target||!(target->flags&4))return 0;const int amount=EffectiveStat(attacker,(unsigned)packed>>16,static_cast<unsigned short>(packed));if(amount<=0)return 0;D2DamageStrc damage{};damage.wResultFlags|=0x4021;damage.fireDamage=amount<<8;damage.hitClass=0x2D;{HitContextScope scope(game,attacker);SUNITDMG_ExecuteEvents(game,attacker,target,1,&damage);SUNITDMG_ExecuteMissileDamage(game,attacker,target,&damage);}return 1;}
