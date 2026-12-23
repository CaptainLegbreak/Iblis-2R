// Non-original caller passes nullptr in the canonical source-proven unused first slot; native LTCG drops its setup entirely.
// Non-original owner/game/player-client prefixes use the same observed layout as379CF0.
struct D2UnitStrc;struct D2GameStrc;struct Owner{char pad[0x60];D2GameStrc* game;int id,type;};struct MonsterData{char pad[0x38];Owner* owner;};struct D2UnitStrc{int type;char p4[0xc];MonsterData* data;char p18[0xc0];void* client;char pE0[8];int ownerType,ownerId;char pF0[0x38];unsigned flagsEx;};
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actual submitted3772D0 returns D2UnitStrc*, not old void opaque declaration.
unsigned short sub_000000014037E960(void*,D2UnitStrc*); // 0x000000014037E960
int sub_0000000140256520(D2UnitStrc*,D2UnitStrc*); // 0x0000000140256520
inline D2UnitStrc* Resolve(D2UnitStrc* unit){if(unit&&unit->type==1&&unit->data){auto owner=unit->data->owner;if(owner&&owner->game){auto result=sub_00000001403772D0(owner->game,owner->type,owner->id);if(result)unit=result;}}return unit;}
inline unsigned short Team(D2UnitStrc* unit){if(unit->client&&unit->type==0)return sub_000000014037E960(unit->client,unit);return 65535;}
// Full verified379E10 body under private noinline linkage exposes the actual unused first formal.
__declspec(noinline)
// 0x0000000140379E10
static int sub_0000000140379E10(void* unused,D2UnitStrc* first,D2UnitStrc* second){first=Resolve(first);second=Resolve(second);if(first!=second){if(first&&first->type==0&&second&&second->type==0){unsigned short a=Team(first),b=Team(second);if(a!=b||b==65535)return 0;}else return sub_0000000140256520(first,second);}return 1;}

void sub_000000014046F4F0(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int); // 0x000000014046F4F0
// Non-original live owner/missile views, signed16 payload words read only for observed missile kind3.
// 0x00000001403FB5E0
int sub_00000001403FB5E0(D2GameStrc* game,D2UnitStrc* missile,D2UnitStrc* target){if(missile&&(missile->flagsEx&0x400)){auto owner=sub_00000001403772D0(game,missile->ownerType,missile->ownerId);if(owner){if(target&&sub_0000000140379E10(nullptr,owner,target)){int x,y;if(missile->type==3&&missile->data){y=*(short*)((char*)missile->data+0xE);x=*(short*)((char*)missile->data+0xC);}else{x=0;y=0;}sub_000000014046F4F0(game,target,owner,x,y);}return 0;}}return 1;}

