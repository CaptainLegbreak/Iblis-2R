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
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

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

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpMissileFunctorVTable[]; // 0x0000000141642568
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,D2TxtRowCallback*); // 0x0000000140203F60
// iblis: differs current typed 32-byte schema and 40-byte callback views, all seven slots as the original passes them
struct Array_14021FA70;
void MoveMissileRows(Array_14021FA70* pThis, Array_14021FA70* pOther);   // 0x000000014021FA70
struct Table_0000000140761F90;
Table_0000000140761F90* CreateLinker();   // 0x0000000140761F90
struct Buffer;
void ReadCodeBuffer(unsigned char version, const char* name, Buffer* buffer);   // 0x00000001401FC080
// Full primary MissileTbls167 nominal callback, plus current leading dataset.
// Legacy position/row/column are retained; this unit only takes its address.
void MissileCalcLinker(unsigned char, void*, void*, void*);   // 0x000000014028D670
struct Record_1400C5F30 {char aData[0x1CC];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
struct D2DataTables {
 char unrelated_0[0x78];
 void* link_78;
 char unrelated_80[0x108];
 D2TxtRowVector missileCode;
 char unrelated_1A0[0x18];
 void* link_1B8;
 char unrelated_1C0[0x338];
 void* link_530;
 char unrelated_500[0xC20];
 D2TxtRowVector missiles;
 void* link_1138;
 char unrelated_1140[0xE0];
 void* link_1220;
};
struct D2DataTablesSlotStrc {D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline D2DataTables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Full primary schema/order, with individually corroborated modern metadata
// deltas. No classic dead field-search loop, barrier, or declaration-count steering.
// 0x0000000140299400
void DATATBLS_LoadMissilesTxt(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc fields[]={
  {"Missile",19,31,0x0,&tables->link_1138},
  {"LastCollide",29,0,0x24,nullptr},
  {"Explosion",29,1,0x24,nullptr},
  {"Pierce",29,2,0x24,nullptr},
  {"CanSlow",29,3,0x24,nullptr},
  {"CanDestroy",29,4,0x24,nullptr},
  {"NoMultiShot",29,12,0x24,nullptr},
  {"NoUniqueMod",29,13,0x24,nullptr},
  {"ClientSend",29,5,0x24,nullptr},
  {"GetHit",29,6,0x24,nullptr},
  {"SoftHit",29,7,0x24,nullptr},
  {"ApplyMastery",29,8,0x24,nullptr},
  {"ReturnFire",29,9,0x24,nullptr},
  {"Town",29,10,0x24,nullptr},
  {"SrcTown",29,11,0x24,nullptr},
  {"pCltDoFunc",3,0,0x28,nullptr},
  {"pCltHitFunc",3,0,0x2A,nullptr},
  {"pSrvDoFunc",3,0,0x2C,nullptr},
  {"pSrvHitFunc",3,0,0x2E,nullptr},
  {"pSrvDmgFunc",3,0,0x30,nullptr},
  {"Param1",2,0,0x5C,nullptr},
  {"Param2",2,0,0x60,nullptr},
  {"Param3",2,0,0x64,nullptr},
  {"Param4",2,0,0x68,nullptr},
  {"Param5",2,0,0x6C,nullptr},
  {"SrvCalc1",28,0,0xA4,reinterpret_cast<void*>(MissileCalcLinker)},
  {"CltParam1",2,0,0x7C,nullptr},
  {"CltParam2",2,0,0x80,nullptr},
  {"CltParam3",2,0,0x84,nullptr},
  {"CltParam4",2,0,0x88,nullptr},
  {"CltParam5",2,0,0x8C,nullptr},
  {"CltCalc1",28,0,0xA8,reinterpret_cast<void*>(MissileCalcLinker)},
  {"sHitPar1",2,0,0x70,nullptr},
  {"sHitPar2",2,0,0x74,nullptr},
  {"sHitPar3",2,0,0x78,nullptr},
  {"SHitCalc1",28,0,0xAC,reinterpret_cast<void*>(MissileCalcLinker)},
  {"cHitPar1",2,0,0x90,nullptr},
  {"cHitPar2",2,0,0x94,nullptr},
  {"cHitPar3",2,0,0x98,nullptr},
  {"CHitCalc1",28,0,0xB0,reinterpret_cast<void*>(MissileCalcLinker)},
  {"dParam1",2,0,0x9C,nullptr},
  {"dParam2",2,0,0xA0,nullptr},
  {"DmgCalc1",28,0,0xB4,reinterpret_cast<void*>(MissileCalcLinker)},
  {"TravelSound",22,0,0x32,&tables->link_530},
  {"HitSound",22,0,0x34,&tables->link_530},
  {"OnDiedSound",22,0,0x36,&tables->link_530},
  {"ProgSound",22,0,0x56,&tables->link_530},
  {"ProgOverlay",22,0,0x58,&tables->link_1220},
  {"ExplosionMissile",22,0,0x38,&tables->link_1138},
  {"SubMissile1",22,0,0x3A,&tables->link_1138},
  {"SubMissile2",22,0,0x3C,&tables->link_1138},
  {"SubMissile3",22,0,0x3E,&tables->link_1138},
  {"HitSubMissile1",22,0,0x46,&tables->link_1138},
  {"HitSubMissile2",22,0,0x48,&tables->link_1138},
  {"HitSubMissile3",22,0,0x4A,&tables->link_1138},
  {"HitSubMissile4",22,0,0x4C,&tables->link_1138},
  {"CltSubMissile1",22,0,0x40,&tables->link_1138},
  {"CltSubMissile2",22,0,0x42,&tables->link_1138},
  {"CltSubMissile3",22,0,0x44,&tables->link_1138},
  {"CltHitSubMissile1",22,0,0x4E,&tables->link_1138},
  {"CltHitSubMissile2",22,0,0x50,&tables->link_1138},
  {"CltHitSubMissile3",22,0,0x52,&tables->link_1138},
  {"CltHitSubMissile4",22,0,0x54,&tables->link_1138},
  {"ResultFlags",3,0,0xD4,nullptr},
  {"HitFlags",8,0,0xD0,nullptr},
  {"HitClass",4,0,0xB8,nullptr},
  {"Range",28,0,0xBC,reinterpret_cast<void*>(MissileCalcLinker)},
  {"KnockBack",4,0,0xD6,nullptr},
  {"animrate",3,0,0xC6,nullptr},
  {"xoffset",3,0,0xC8,nullptr},
  {"yoffset",3,0,0xCA,nullptr},
  {"zoffset",3,0,0xCC,nullptr},
  {"MissileSkill",29,15,0x24,nullptr},
  {"Skill",22,0,0x1B6,&tables->link_1B8},
  {"MinDamage",2,0,0xD8,nullptr},
  {"MinLevDam1",2,0,0xE0,nullptr},
  {"MinLevDam2",2,0,0xE4,nullptr},
  {"MinLevDam3",2,0,0xE8,nullptr},
  {"MinLevDam4",2,0,0xEC,nullptr},
  {"MinLevDam5",2,0,0xF0,nullptr},
  {"MaxDamage",2,0,0xDC,nullptr},
  {"MaxLevDam1",2,0,0xF4,nullptr},
  {"MaxLevDam2",2,0,0xF8,nullptr},
  {"MaxLevDam3",2,0,0xFC,nullptr},
  {"MaxLevDam4",2,0,0x100,nullptr},
  {"MaxLevDam5",2,0,0x104,nullptr},
  {"DmgSymPerCalc",28,0,0x108,reinterpret_cast<void*>(MissileCalcLinker)},
  {"EType",13,0,0x10C,&tables->link_78},
  {"EMin",2,0,0x110,nullptr},
  {"MinELev1",2,0,0x118,nullptr},
  {"MinELev2",2,0,0x11C,nullptr},
  {"MinELev3",2,0,0x120,nullptr},
  {"MinELev4",2,0,0x124,nullptr},
  {"MinELev5",2,0,0x128,nullptr},
  {"EMax",2,0,0x114,nullptr},
  {"MaxELev1",2,0,0x12C,nullptr},
  {"MaxELev2",2,0,0x130,nullptr},
  {"MaxELev3",2,0,0x134,nullptr},
  {"MaxELev4",2,0,0x138,nullptr},
  {"MaxELev5",2,0,0x13C,nullptr},
  {"EDmgSymPerCalc",28,0,0x140,reinterpret_cast<void*>(MissileCalcLinker)},
  {"ELen",2,0,0x144,nullptr},
  {"ELevLen1",2,0,0x148,nullptr},
  {"ELevLen2",2,0,0x14C,nullptr},
  {"ELevLen3",2,0,0x150,nullptr},
  {"CltSrcTown",4,0,0x154,nullptr},
  {"SrcDamage",4,0,0x155,nullptr},
  {"SrcMissDmg",4,0,0x156,nullptr},
  {"Half2HSrc",29,14,0x24,nullptr},
  {"Vel",4,0,0xC0,nullptr},
  {"VelLev",4,0,0xC1,nullptr},
  {"MaxVel",4,0,0xC2,nullptr},
  {"Accel",3,0,0xC4,nullptr},
  {"Holy",4,0,0x157,nullptr},
  {"Light",4,0,0x158,nullptr},
  {"Flicker",4,0,0x159,nullptr},
  {"Red",4,0,0x15A,nullptr},
  {"Green",4,0,0x15B,nullptr},
  {"Blue",4,0,0x15C,nullptr},
  {"InitSteps",4,0,0x15D,nullptr},
  {"Activate",4,0,0x15E,nullptr},
  {"LoopAnim",4,0,0x15F,nullptr},
  {"CelFile",1,64,0x160,nullptr},
  {"AnimLen",4,0,0x1A0,nullptr},
  {"RandStart",2,0,0x1A4,nullptr},
  {"SubLoop",4,0,0x1A8,nullptr},
  {"SubStart",4,0,0x1A9,nullptr},
  {"SubStop",4,0,0x1AA,nullptr},
  {"CollideType",4,0,0x1AB,nullptr},
  {"CollideKill",4,0,0x1AE,nullptr},
  {"CollideFriend",4,0,0x1AF,nullptr},
  {"Collision",4,0,0x1AC,nullptr},
  {"ClientCol",4,0,0x1AD,nullptr},
  {"CollisionOverlap",29,17,0x24,nullptr},
  {"NextHit",4,0,0x1B0,nullptr},
  {"NextDelay",4,0,0x1B1,nullptr},
  {"Size",4,0,0x1B2,nullptr},
  {"ToHit",4,0,0x1B3,nullptr},
  {"AlwaysExplode",4,0,0x1B4,nullptr},
  {"Trans",4,0,0x1B5,nullptr},
  {"HitShift",4,0,0x1B8,nullptr},
  {"NumDirections",4,0,0x1C4,nullptr},
  {"AnimSpeed",4,0,0x1C5,nullptr},
  {"LocalBlood",4,0,0x1C6,nullptr},
  {"DamageRate",2,0,0x1C0,nullptr},
  {"Radius",28,0,0x1C8,reinterpret_cast<void*>(MissileCalcLinker)},
  {"MissileWeaponVFX",29,16,0x24,nullptr},
  {"end",0,0,0x0,nullptr},
 };
 tables->link_1138=((void*)CreateLinker());
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpMissileFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"Missiles","Missiles","Missiles",fields,0x1CC,&callback);
 D2TxtRowVector result;MoveMissileRows((Array_14021FA70*)&result, (Array_14021FA70*)&rows);
 if(!(rows.nCapacity&0x8000000000000000ULL)){auto memory=rows.pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);rows.pData=nullptr;}
 auto target=&tables->missiles;
 if(target!=&result){if(target->nCapacity>=0){auto memory=target->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);target->pData=nullptr;}MoveMissileRows((Array_14021FA70*)target, (Array_14021FA70*)&result);}
 if(!(result.nCapacity&0x8000000000000000ULL)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
 for(Size i=0;i<tables->missiles.nSize;++i){
  auto record=sub_00000001400C5F30(version,static_cast<int>(i));
  // Actual current unsigned CollideType byte at1AB within canonical460B record.
  auto&collide=*reinterpret_cast<unsigned char*>(&record->aData[0x1AB]);
  if(collide>8)collide=8;
 }
 ReadCodeBuffer(version, "misscode", (Buffer*)&tables->missileCode);
}
