#include "D2Assert.h"
// Complete supported93847 Difficulty schema and ordinary row-vector flow; current normal retail version/count assertions corroborated.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141725FD0[]; // 0x0000000141725FD0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_14024C310;
void sub_000000014024C310(Array_14024C310* pThis, Array_14024C310* pOther);   // 0x000000014024C310
struct Tables{char gap[0x1518];D2VectorStrc difficulties;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x0000000140246960
void DATATBLS_LoadDifficultyLevelsTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
        { "ResistPenalty", 2, 0, 0x00, nullptr },
        { "ResistPenaltyNonExpansion", 2, 0, 0x04, nullptr },
        { "DeathExpPenalty", 2, 0, 0x08, nullptr },
        { "LifeStealDivisor", 2, 0, 0x1C, nullptr },
        { "ManaStealDivisor", 2, 0, 0x20, nullptr },
        { "MonsterSkillBonus", 2, 0, 0x0C, nullptr },
        { "MonsterFreezeDivisor", 2, 0, 0x10, nullptr },
        { "MonsterColdDivisor", 2, 0, 0x14, nullptr },
        { "AiCurseDivisor", 2, 0, 0x18, nullptr },
        { "UniqueDamageBonus", 2, 0, 0x28, nullptr },
        { "ChampionDamageBonus", 2, 0, 0x24, nullptr },
        { "PlayerDamagePercentVSPlayer", 2, 0, 0x2C, nullptr },
        { "PlayerDamagePercentVSMercenary", 2, 0, 0x30, nullptr },
        { "PlayerDamagePercentVSPrimeEvil", 2, 0, 0x34, nullptr },
        { "PlayerHitReactBufferVSPlayer", 2, 0, 0x38, nullptr },
        { "PlayerHitReactBufferVSMonster", 2, 0, 0x3C, nullptr },
        { "MercenaryDamagePercentVSPlayer", 2, 0, 0x40, nullptr },
        { "MercenaryDamagePercentVSMercenary", 2, 0, 0x44, nullptr },
        { "MercenaryDamagePercentVSBoss", 2, 0, 0x48, nullptr },
        { "MercenaryMaxStunLength", 2, 0, 0x4C, nullptr },
        { "PrimeEvilDamagePercentVSPlayer", 2, 0, 0x50, nullptr },
        { "PrimeEvilDamagePercentVSMercenary", 2, 0, 0x54, nullptr },
        { "PrimeEvilDamagePercentVSPet", 2, 0, 0x58, nullptr },
        { "PetDamagePercentVSPlayer", 2, 0, 0x5C, nullptr },
        { "MonsterCEDamagePercent", 2, 0, 0x60, nullptr },
        { "MonsterFireEnchantExplosionDamagePercent", 2, 0, 0x64, nullptr },
        { "StaticFieldMin", 2, 0, 0x68, nullptr },
        { "GambleRare", 2, 0, 0x6C, nullptr },
        { "GambleSet", 2, 0, 0x70, nullptr },
        { "GambleUnique", 2, 0, 0x74, nullptr },
        { "GambleUber", 2, 0, 0x78, nullptr },
        { "GambleUltra", 2, 0, 0x7C, nullptr },
        { "ResistFloor", 2, 0, 0x80, nullptr },
        { "end", 0, 0, 0x00, nullptr },
 };
 {
  D2VectorStrc rows;Callback callback(g_0000000141725FD0,&rows);
  DATATBLS_CompileTxt(version,"difficultylevels","difficultylevels","difficultylevels",fields,132,&callback);
  D2VectorStrc result;sub_000000014024C310((Array_14024C310*)&result, (Array_14024C310*)&rows);FreeVector(&rows);
  auto target=&table->difficulties;
  if(target!=&result){FreeVector(target);sub_000000014024C310((Array_14024C310*)target, (Array_14024C310*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 D2_ASSERT(table->difficulties.nSize==3);
}
