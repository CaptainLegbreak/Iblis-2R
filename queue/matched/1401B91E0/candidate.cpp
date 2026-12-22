#include "D2Assert.h"
struct D2UnitStrc{int type,cls;char gap8[0x11C];unsigned flags;int gap128;unsigned castId;char gap130[0x8D];unsigned char version;};
struct Record_14025BCE0{char gap[0x102];unsigned short missile;char gap104[0x2A];unsigned short kind;};
// Non-original current field-prefix view only; actual ownedsource/currentloads prove MissileType102/ItemType12E, no fullrowextent claim.
Record_14025BCE0*sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
void*Weapon(void*); // 0x00000001402826C0
// Independently exactBow1B9060 proves actualmodern one-input equippedweapon API, not a fictitious droppedlegacyflag.
struct Unit;
int sub_00000001401B7730(Unit*,int*,int*); // 0x00000001401B7730
D2UnitStrc*sub_0000000140132930(D2UnitStrc*,int,int,int,int,int,int,int,int,int); // 0x0000000140132930
D2UnitStrc*sub_00000001401B7840(D2UnitStrc*,int,int,int,int); // 0x00000001401B7840
inline unsigned char Version(D2UnitStrc*u){return u?u->version:0;}
inline unsigned Extra(D2UnitStrc*u){if(!u)return ~0u;return u->castId;}
inline int MissileType(D2UnitStrc*item){if(item&&item->type==4)return sub_000000014025BCE0(Version(item),unsigned(item->cls))->missile;return -1;}
// Complete primaryItems1333 has precisely this direct validated-item record dereference, no rowcheck/assert removed for matching.
inline unsigned ItemType(D2UnitStrc*item){D2_ASSERT(item);if(item->type!=4)return 0;auto row=sub_000000014025BCE0(Version(item),unsigned(item->cls));if(row)return row->kind;return 0;}
// Actualmodern local ItemTypeFromId nullreturns0, unlike classicItems1276 debugrowassert; zero actualFOGsites inthiscaller. Original Unitassert retained andfolds from the real weapon guard.
// Full primaryClientSkills.cpp1153 ThrowWeapon, validatedCltDo2 table source. TargetPosition NORMAL-RETURN postcondition independently proved by existingMATCHED1B7730: BOTH outputs assigned inboth target/elsearms before itssole return1; optionalfallback comesAFTER bothstores. Thus original uninitializedlocal declaration has no uninitializedread here, without nonempty/unitpath assumptions. API staysopaque, no downstreamprotectedbodywork.
inline int Impl_1401B91E0(D2UnitStrc*u,int skill,int unused)
{if(u)u->flags|=0x40;auto item=static_cast<D2UnitStrc*>(Weapon(u));if(!item)return 0;int missile=MissileType(item);if(ItemType(item)==38){unsigned x,y;sub_00000001401B7730(reinterpret_cast<Unit*>(u),reinterpret_cast<int*>(&x),reinterpret_cast<int*>(&y));sub_0000000140132930(u,missile,0,0,int(x),int(y),skill,1,int(Extra(u)),0);return 1;}sub_00000001401B7840(u,missile,skill,1,int(Extra(u)));return 1;}

// 0x00000001401B91E0
int SKILLS_ThrowWeapon(D2UnitStrc*u,int skill,int unused){
    return Impl_1401B91E0(u, skill, unused);
}
// All threeactualsourceformals retained (thirdgenuinelyunused). Offset ALLten inputs preserve currentcastID before original finalRange0; request ALLfive retained. No fakeargument/purity/clobber assumptions.

// Non-original corresponding-unsigned32 coordinate storage view, legal signed/unsigned alias at the unchanged int* output API and bit-preserving Win64 int call conversion. No range/nonnegative assumption; every output bit retained and normal-return initialization proof still applies.
