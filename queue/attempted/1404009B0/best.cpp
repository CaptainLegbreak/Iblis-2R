#include <cstdint>
struct Missile{char pad[12];short skill,level;char pad2[0x20];int expire;};
struct D2UnitStrc{int type;char pad[12];Missile* missile;char pad2[0xd0];int ownerType,ownerId;char pad3[0x38];unsigned flags;};
struct D2GameStrc{char pad[0x106];unsigned char version;char pad2[0x69];int frame;};
struct Object_1402019A0;
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
// iblis: differs Actual submitted3772D0 returns D2UnitStrc*; old void caller declaration discarded the result.
int sub_0000000140293A70(unsigned char,Object_1402019A0*,int,int); // 0x140293A70
struct Damage{char pad[0x38];union{unsigned long long pair;struct{int type,length;};};};
inline Missile* GetMissile(D2UnitStrc* unit){if(unit&&unit->type==3)return unit->missile;return nullptr;}
// non-original: adjusted integer field-address view retains observed nullable-expiration guard without null-member arithmetic.
inline int Expire(D2UnitStrc* unit){auto data=GetMissile(unit);if(!data)return 0;auto field=reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(data)+0x30);return field?*field:0;}
// 0x1404009B0
void sub_00000001404009B0(D2GameStrc* game,D2UnitStrc* unit,void* target,Damage* damage){if(unit&&(unit->flags&0x400)){auto owner=sub_00000001403772D0(game,unit->ownerType,unit->ownerId);if(owner&&target){auto data=GetMissile(unit);int skill=data?data->skill:0;int level=data?data->level:0;int time=Expire(unit)-game->frame;if(time>=10&&time<=sub_0000000140293A70(game->version,reinterpret_cast<Object_1402019A0*>(owner),skill,level)){damage->length=time;return;}}}damage->pair=0;}
