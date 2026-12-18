// iblis: std:c++17
// 0x00000001404186F0  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats, used by "desecrate"): hits a unit with a damage of the chosen kind (0 to 12; 6, 7, 8 and 10 do
// nothing) and up to two values, as an event hit (0x14044CE80) and a missile hit (0x14044A9B0), with a fresh cast id
// on the attacker for the hit. Returns 1.
// The damage context's inline list and erased callback follow the verified damage routines (0x1405200A0).
struct D2UnitStrc;
struct D2GameStrc;
struct DamageAllocator;

struct D2GameStrc
{
    unsigned char pad0[0x106];
    unsigned char nDataSet;
};

struct D2SkillsTxt
{
    unsigned char pad0[0x190];
    int dwCalc;
};

struct DamageAllocator
{
    virtual void V00();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // +0x08
    virtual void V10();
    virtual void V18();
    virtual void Free(void* pBlock);                                             // +0x20
};

DamageAllocator* FOG_GetAllocator();  // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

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
            if (nTaggedObject & 1)
            {
                FOG_GetAllocator()->Free(GetObject());
            }
            nTaggedObject = 1;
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

    __forceinline DamageList() : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            FOG_GetAllocator()->Free(pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;                         // +0x00
    unsigned short wResultFlags;                     // +0x04
    char _unk0x06[0x6];
    unsigned char unk0C;                             // +0x0C
    char _unk0x0D[0xB];
    int nTickCount;                                  // +0x18
    int dwEnDmgPct;                                  // +0x1C
    int dwFireDamage;                                // +0x20
    int dwBurnDamage;                                // +0x24
    int dwBurnLen;                                   // +0x28
    int dwLtngDamage;                                // +0x2C
    int dwMagDamage;                                 // +0x30
    int dwColdDamage;                                // +0x34
    int dwPoisDamage;                                // +0x38
    int dwPoisLen;                                   // +0x3C
    DamageList damageList;                           // +0x40
    int dwColdLen;                                   // +0x118
    int dwFrzLen;                                    // +0x11C
    union
    {
        int nField0120;                              // +0x120
        unsigned long long unk120;                   // +0x120
    };
    union
    {
        int nField0128;                              // +0x128
        unsigned int unk128;                         // +0x128
    };
    int nCalculatedEffect;                           // +0x12C
    void* unk130;                                    // +0x130
    int n138;                                        // +0x138
    char _unk0x13C[0x8];
    int nEffectParam;                                // +0x144
    bool bEffectEnabled;                             // +0x148
    union
    {
        unsigned char nConvType;                     // +0x149
        bool unk149;                                 // +0x149
    };
    char _unk0x14A[0x2];
    union
    {
        int dwConvPct;                               // +0x14C
        unsigned int unk14C;                         // +0x14C
    };
    char _unk0x150[0x8];
    DamageCallbackStorage callback;                  // +0x158
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

int GetUnitCastId(D2UnitStrc*);  // 0x000000014034B6C0
int GenerateUnitCastId(D2GameStrc* pGame);
void SetUnitCastId(D2UnitStrc*, int);
void SUNITDMG_ExecuteEvents(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, D2DamageStrc*);  // 0x000000014044CE80
void SUNITDMG_ExecuteMissileDamage(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, D2DamageStrc*);  // 0x000000014044A9B0

// 0x00000001404186F0
int sub_00000001404186F0(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, int nType, int nValue1, int nValue2)
{
    D2DamageStrc tDamage{};
    switch (nType)
    {
    case 0:
        tDamage.nTickCount = nValue1;
        break;
    case 1:
        tDamage.dwFireDamage = nValue1;
        break;
    case 2:
        tDamage.dwLtngDamage = nValue1;
        break;
    case 3:
        tDamage.dwMagDamage = nValue1;
        break;
    case 4:
        tDamage.dwColdDamage = nValue1;
        tDamage.dwColdLen = nValue2;
        break;
    case 5:
        tDamage.dwPoisDamage = nValue1;
        tDamage.dwPoisLen = nValue2;
        tDamage.unk0C = 1;
        break;
    case 9:
        tDamage.nCalculatedEffect = nValue2;
        break;
    case 11:
        tDamage.dwBurnDamage = nValue1;
        tDamage.dwBurnLen = nValue2;
        break;
    case 12:
        tDamage.dwFrzLen = nValue2;
        break;
    default:
        return 1;
    }

    tDamage.dwHitFlags |= 0x1000;
    tDamage.wResultFlags |= 0x4001;
    const int nOldCastId = GetUnitCastId(pAttacker);
    SetUnitCastId(pAttacker, GenerateUnitCastId(pGame));
    SUNITDMG_ExecuteEvents(pGame, pAttacker, pDefender, 1, &tDamage);
    SUNITDMG_ExecuteMissileDamage(pGame, pAttacker, pDefender, &tDamage);
    SetUnitCastId(pAttacker, nOldCastId);
    return 1;
}
