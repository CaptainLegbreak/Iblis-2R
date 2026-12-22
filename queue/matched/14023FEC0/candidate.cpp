#include "D2Assert.h"
using Size = unsigned long long;

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct Array_14024C960;
void D2TxtRowVector_MoveFrom(Array_14024C960* pThis, Array_14024C960* pOther);   // 0x000000014024C960

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141725EF0

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables {char prefix[0x38];void*bodyLocLink;char gap1[0x1200-0x40];void*skillLink;char gap2[0x1278-0x1208];D2TxtRowVector tTable;char gap3[0x1360-0x1290];void*itemTypeLink;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}

unsigned short ParseString(const char*); // 0x000000014023D9F0
// iblis: differs new independently verified108B23D9F0 body proves ushort(constchar*) StringId getter; olderfour-input schema-callback declarations were weak/inferred. Sourcefield24 holds this actualstring lookup function.
struct D2CharStatsRecord;
void sub_000000014023DA60(D2CharStatsRecord*,Size); // 0x000000014023DA60
// Currentparent tail proves extractedwholecharstats-name postprocess: data/count aftervectorpublication, precisely complete supportedreference finalblock. Keptopaque, no body/clobber claims.
// 0x000000014023FEC0
void sub_000000014023FEC0(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "class", 1, 15, 0x20, nullptr },
        { "str", 4, 0, 0x30, nullptr },
        { "dex", 4, 0, 0x31, nullptr },
        { "vit", 4, 0, 0x33, nullptr },
        { "int", 4, 0, 0x32, nullptr },
        { "stamina", 4, 0, 0x34, nullptr },
        { "hpadd", 4, 0, 0x35, nullptr },
        { "ManaRegen", 4, 0, 0x36, nullptr },
        { "ToHitFactor", 2, 0, 0x38, nullptr },
        { "WalkVelocity", 4, 0, 0x3C, nullptr },
        { "RunVelocity", 4, 0, 0x3D, nullptr },
        { "RunDrain", 4, 0, 0x3E, nullptr },
        { "LifePerLevel", 4, 0, 0x3F, nullptr },
        { "StaminaPerLevel", 4, 0, 0x40, nullptr },
        { "ManaPerLevel", 4, 0, 0x41, nullptr },
        { "LifePerVitality", 4, 0, 0x42, nullptr },
        { "StaminaPerVitality", 4, 0, 0x43, nullptr },
        { "ManaPerMagic", 4, 0, 0x44, nullptr },
        { "BlockFactor", 4, 0, 0x45, nullptr },
        { "basewclass", 9, 0, 0x48, nullptr },
        { "MinimumCastingDelay", 2, 0, 0x50, nullptr },
        { "StrAllSkills", 24, 0, 0x54, reinterpret_cast<void*>(ParseString) },
        { "StrSkillTab1", 24, 0, 0x56, reinterpret_cast<void*>(ParseString) },
        { "StrSkillTab2", 24, 0, 0x58, reinterpret_cast<void*>(ParseString) },
        { "StrSkillTab3", 24, 0, 0x5A, reinterpret_cast<void*>(ParseString) },
        { "StrClassOnly", 24, 0, 0x5C, reinterpret_cast<void*>(ParseString) },
        { "StartSkill", 22, 0, 0xB0, &pDataTables->skillLink },
        { "Skill 1", 22, 0, 0xB2, &pDataTables->skillLink },
        { "Skill 2", 22, 0, 0xB4, &pDataTables->skillLink },
        { "Skill 3", 22, 0, 0xB6, &pDataTables->skillLink },
        { "Skill 4", 22, 0, 0xB8, &pDataTables->skillLink },
        { "Skill 5", 22, 0, 0xBA, &pDataTables->skillLink },
        { "Skill 6", 22, 0, 0xBC, &pDataTables->skillLink },
        { "Skill 7", 22, 0, 0xBE, &pDataTables->skillLink },
        { "Skill 8", 22, 0, 0xC0, &pDataTables->skillLink },
        { "Skill 9", 22, 0, 0xC2, &pDataTables->skillLink },
        { "Skill 10", 22, 0, 0xC4, &pDataTables->skillLink },
        { "StatPerLevel", 4, 0, 0x4C, nullptr },
        { "SkillsPerLevel", 4, 0, 0x4D, nullptr },
        { "LightRadius", 3, 0, 0x4E, nullptr },
        { "HealthPotionPercent", 2, 0, 0xC8, nullptr },
        { "ManaPotionPercent", 2, 0, 0xCC, nullptr },
        { "item1loc", 13, 0, 0x64, &pDataTables->bodyLocLink },
        { "item2loc", 13, 0, 0x6C, &pDataTables->bodyLocLink },
        { "item3loc", 13, 0, 0x74, &pDataTables->bodyLocLink },
        { "item4loc", 13, 0, 0x7C, &pDataTables->bodyLocLink },
        { "item5loc", 13, 0, 0x84, &pDataTables->bodyLocLink },
        { "item6loc", 13, 0, 0x8C, &pDataTables->bodyLocLink },
        { "item7loc", 13, 0, 0x94, &pDataTables->bodyLocLink },
        { "item8loc", 13, 0, 0x9C, &pDataTables->bodyLocLink },
        { "item9loc", 13, 0, 0xA4, &pDataTables->bodyLocLink },
        { "item10loc", 13, 0, 0xAC, &pDataTables->bodyLocLink },
        { "item1", 9, 0, 0x60, nullptr },
        { "item1count", 4, 0, 0x65, nullptr },
        { "item1quality", 4, 0, 0x66, nullptr },
        { "item2", 9, 0, 0x68, nullptr },
        { "item2count", 4, 0, 0x6D, nullptr },
        { "item2quality", 4, 0, 0x6E, nullptr },
        { "item3", 9, 0, 0x70, nullptr },
        { "item3count", 4, 0, 0x75, nullptr },
        { "item3quality", 4, 0, 0x76, nullptr },
        { "item4", 9, 0, 0x78, nullptr },
        { "item4count", 4, 0, 0x7D, nullptr },
        { "item4quality", 4, 0, 0x7E, nullptr },
        { "item5", 9, 0, 0x80, nullptr },
        { "item5count", 4, 0, 0x85, nullptr },
        { "item5quality", 4, 0, 0x86, nullptr },
        { "item6", 9, 0, 0x88, nullptr },
        { "item6count", 4, 0, 0x8D, nullptr },
        { "item6quality", 4, 0, 0x8E, nullptr },
        { "item7", 9, 0, 0x90, nullptr },
        { "item7count", 4, 0, 0x95, nullptr },
        { "item7quality", 4, 0, 0x96, nullptr },
        { "item8", 9, 0, 0x98, nullptr },
        { "item8count", 4, 0, 0x9D, nullptr },
        { "item8quality", 4, 0, 0x9E, nullptr },
        { "item9", 9, 0, 0xA0, nullptr },
        { "item9count", 4, 0, 0xA5, nullptr },
        { "item9quality", 4, 0, 0xA6, nullptr },
        { "item10", 9, 0, 0xA8, nullptr },
        { "item10count", 4, 0, 0xAD, nullptr },
        { "item10quality", 4, 0, 0xAE, nullptr },
        { "TwoHandedOffHandRestrictItemType",15,0,0xD0,&pDataTables->itemTypeLink },
        { "TwoHandedDamageAsOneHanded",4,0,0xD2,nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    // Actual supportedCharStats reference keeps publication pointer in the outer lifecycle scope.
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "charstats", "charstats", "charstats", pTbl, 0xD4, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_14024C960*)&tResult, (Array_14024C960*)&tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom((Array_14024C960*)pTarget, (Array_14024C960*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    Size count=pDataTables->tTable.nSize;
    auto data=static_cast<D2CharStatsRecord*>(pTarget->pData);
    sub_000000014023DA60(data,count);
}
