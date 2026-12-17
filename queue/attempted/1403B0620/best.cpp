#include "D2Assert.h"
using U64=unsigned long long;
struct Seed{unsigned low,high;};struct Unit{char prefix[0x28];Seed seed;};
struct Damage{char prefix[0x18];int physical;char gap1c[4];int fire,burn,burnLength,lightning,magic,cold,poison,poisonLength;char gap40[0xd8];int coldLength,freezeLength,life,mana,stamina,stun;char gap130[0x14];unsigned hitClass;};
inline Seed*GetSeed(Unit*u){D2_ASSERT(u);return &u->seed;}
inline U64 Roll(Seed*seed){U64 value=U64(seed->low)*0x6ac690c5ull+seed->high;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return value;}
// non-original explicit shared cold block replaces two identical operations after their distinct actual length stores.
// Source D2MOO Skills.cpp1868 SKILLS_AddElementalDamage0056C8E0, D2R expanded Damage layout.
// 0x1403B0620
void sub_00000001403B0620(Unit*unit,Damage*damage,int element,int value,int length,int*resist,int*chosen){if(element==10){static constexpr int types[]={1,2,4,5};element=types[(unsigned)Roll(GetSeed(unit))&3];if(length<=0)length=50;if(chosen)*chosen=element;}int stat=-1;switch(element){case 1:damage->hitClass=0x20;damage->fire+=value;stat=39;break;case 2:damage->hitClass=0x40;damage->lightning+=value;stat=41;break;case 3:stat=37;damage->magic+=value;break;case 4:damage->coldLength=length;applyCold:damage->cold+=value;stat=43;damage->hitClass=0x30;break;case 5:damage->poisonLength=length;damage->poison+=value;damage->hitClass=0x50;stat=45;break;case 6:damage->life+=value;break;case 7:damage->mana+=value;break;case 8:damage->stamina+=value;break;case 9:damage->hitClass=0x60;damage->stun+=length+value;break;case 11:damage->burnLength=length;damage->burn+=value;break;case 12:damage->freezeLength=length;goto applyCold;default:damage->physical+=value;break;}if(resist)*resist=stat;}


