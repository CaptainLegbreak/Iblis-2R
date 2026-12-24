#include "D2Assert.h"
struct Unit{int type,cls;unsigned id;char gapC[0x1B1];unsigned char version;};
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
// Canonical unchanged opaque path-target API; returned pointer consumed as Unit.
int sub_00000001400F5790(int); // 0x1400F5790
// Known public ROSTERPETS_FindRosterIndex ownerGUID API, DECLARATION ONLY.
// No protected implementation read/reconstructed/included/executed.
int sub_00000001400F5790(int); // 0x1400F5790
// Known public ROSTER_GetPetType index API from complete primary caller.
struct PetType{char gap0[4];unsigned flags;char tail[0xC0];};
static_assert(sizeof(PetType)==0xC8,"actual current row stride");
struct Tables{char gap0[0x12F8];PetType*petTypes;unsigned long long count;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16Bdataset slots, PetType pointer12F8/count1300.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline unsigned Guid(Unit*u){ unsigned r = ~0u; if (u) r = u->id; return r; }
__forceinline PetType*GetPetType(unsigned char v,int index){D2_ASSERT(v>=1&&v<=3);if(index>=0){auto t=g_aDataTables[v].t;if(static_cast<unsigned long long>(index)<t->count)return &t->petTypes[index];}return nullptr;}
// Validated classicClientStart3 full primary Client/SKILLS/Skills.cpp1093.
// Opaque ordinary ROSTER/CUNIT APIs retained with exact observed inputs; only
// this ordinary caller is reconstructed, never any protected implementation.
// 0x140181AC0
int sub_0000000140181AC0(Unit*u,int skillId,int skillLevel){auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(!target)return 0;if((target?target->type:6)!=1)return 0;unsigned owner=static_cast<unsigned>(sub_00000001400F5790(target->id));if(owner!=Guid(u))return 0;int index=sub_00000001400F5790(target->id);auto record=GetPetType(Version(u),index);if(!record)return 0;if(!(record->flags&8))return 0;return 1;}
