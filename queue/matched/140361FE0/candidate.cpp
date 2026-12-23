// Full PlayerPets.cpp240 KillPet; exact3632B0 caller, modern inventory cleanup known392C20.
#include "D2Assert.h"
struct D2GameStrc {char pad[0x106];unsigned char version;};
struct D2UnitStrc {int type,cls;unsigned id;int mode;char pad10[0xD8];int ownerType,ownerId;char padF0[0x34];unsigned flags,flagsEx;char pad12C[0x2C];D2UnitStrc*next;};
struct PetArg {int nPetGUID,nUnitGUID;unsigned short nPetClass,padA;int nPetType,nSeed,nName,unused18;};
struct ModeChange {int mode;D2UnitStrc*unit,*target;int x,y;unsigned char direction,event;unsigned short pad22;int velocity;unsigned char distance,pad29;unsigned short pad2A;};
static_assert(sizeof(ModeChange)==48 && sizeof(PetArg)==28,"actual source records");
struct Record_14006CAE0 {char aData[0x1FC];};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
struct Unit_14027D6D0;
void*sub_000000014027D6D0(Unit_14027D6D0*); // 0x000000014027D6D0
struct Game_14041B130;struct Inventory;
void sub_0000000140392C20(Game_14041B130*,Inventory*); // 0x0000000140392C20
D2UnitStrc**sub_0000000140377260(int,D2GameStrc*,unsigned); // 0x0000000140377260
D2UnitStrc*sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
void Kill(D2GameStrc* pGame, D2UnitStrc* pDefender, D2UnitStrc* pAttacker, int bPetKill);   // 0x0000000140399A60
struct SlotState_1403E5120;
void sub_00000001403E5120(D2UnitStrc*,int,SlotState_1403E5120*); // 0x00000001403E5120
int sub_00000001403E4A40(D2GameStrc*,ModeChange*,int); // 0x00000001403E4A40
// iblis: differs actual42CB20 tests the int result, as exact3896E0 documents; this caller discards it.
struct Unit_14041B130;
void sub_0000000140361F30(Game_14041B130*,Unit_14041B130*,Unit_14041B130*); // 0x0000000140361F30
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
struct D2GameStrc;
struct D2UnitStrc;
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);
void sub_0000000140378EF0(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x0000000140378EF0
// All callback/API bodies remain opaque; PetArg is semantic iterator context, no wire encoding.
inline D2UnitStrc*Find(D2GameStrc*g,unsigned id){D2_ASSERT(g);auto bucket=sub_0000000140377260(1,g,id);if(!bucket)return nullptr;for(D2UnitStrc*u=*bucket;u;u=u->next)if(u->id==id)return u;return nullptr;}
inline int MonFlag(unsigned char v,int id,int flag){auto row=sub_000000014006CAE0(v,id);if(!row)return 0;return static_cast<unsigned char>(row->aData[0x3C+(flag>>3)])&(1<<(flag&7));}
inline D2UnitStrc*Owner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
// 0x0000000140361FE0
void sub_0000000140361FE0(D2GameStrc*g,int id){
 D2UnitStrc*pet=Find(g,id);if(!pet)return;
 void*inventory=sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pet));if(inventory)sub_0000000140392C20(reinterpret_cast<Game_14041B130*>(g),static_cast<Inventory*>(inventory));
 D2_ASSERT(!(pet->flagsEx&0x100));pet->flags|=0x4000000;
 if(MonFlag(g->version,pet->cls,15)){Kill((D2GameStrc*)g, (D2UnitStrc*)pet, 0, 0);}else{ModeChange change;sub_00000001403E5120(pet,0,reinterpret_cast<SlotState_1403E5120*>(&change));change.target=Owner(g,pet);sub_00000001403E4A40(g,&change,1);}
 PetArg arg={};arg.nPetGUID=id;sub_0000000140378EF0((D2GameStrc*)(reinterpret_cast<Game_14041B130*>(g)), reinterpret_cast<void(*)(D2GameStrc*,D2UnitStrc*,void*)>(sub_0000000140361F30), (void*)(reinterpret_cast<Unit_14041B130*>(&arg)));
}
