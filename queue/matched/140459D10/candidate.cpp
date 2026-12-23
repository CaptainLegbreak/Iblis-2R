struct D2GameStrc;
struct D2UnitStrc
{
    int dwUnitType;                                        // +0x00
    int dwClassId;                                     // +0x04
};
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x0000000140256210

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
    union
    {
        struct
        {
            unsigned int dwHitFlags;                 // +0x00
            unsigned short wResultFlags;             // +0x04
            unsigned short wExtra;                   // +0x06
            int _unk0x08[4];
            int nTickCount;                          // +0x18
            int dwEnDmgPct;                          // +0x1C
            int _unk0x20[8];
        };
        int aHead[0x10] = {};
    };
    DamageList damageList;                           // +0x40
    union
    {
        struct
        {
            int dwColdLen;                           // +0x118
            int dwFrzLen;                            // +0x11C
            int _unk0x120[5];
            int nAmount;                             // +0x134
            int _unk0x138[3];
            int nEffectParam;                        // +0x144
            bool bHitClassActiveSet;                 // +0x148
            unsigned char nConvType;                 // +0x149
            char _unk0x14A[0x2];
            int dwConvPct;                           // +0x14C
            int _unk0x150[2];
        };
        int aTail[0x10] = {};
    };
    DamageCallbackStorage callback;                  // +0x158

    D2DamageStrc() = default;
    __forceinline ~D2DamageStrc() {}
};
static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

void SUNITDMG_ExecuteEvents(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nFlags, D2DamageStrc* pDamage);   // 0x0000000140398940
void SUNITDMG_ExecuteMissileDamage(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage);   // 0x000000014039A0C0

// A Paladin player takes an eighth of a value from its stats as damage, from itself.
// 0x0000000140459D10
void sub_0000000140459D10(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    if (pUnit->dwUnitType != 0 || pUnit->dwClassId != 3)
        return;
    const int nValue = STATLIST_GetMaxLifeFromUnit(pUnit);
    D2DamageStrc tDamage;
    tDamage.dwHitFlags |= 0x1000;
    tDamage.wResultFlags |= 4;
    tDamage.nTickCount = nValue / 8;
    tDamage.nAmount = nValue / 8;
    SUNITDMG_ExecuteEvents(pGame, pUnit, pUnit, 0, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pUnit, pUnit, &tDamage);
}
