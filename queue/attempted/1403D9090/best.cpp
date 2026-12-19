struct Game;struct Unit;struct AI{char gap[0x38];unsigned short flags;char gap3A[0x26];Game*game;int ownerId,ownerType;};struct MonsterData{char gap[0x38];AI*ai;};struct Unit{int type,classId,id,mode;MonsterData*data;};
Unit*sub_00000001403772D0(Game*,int,int); // 0x1403772D0
// iblis: differs equivalent actual Unit/Game identities, partial consumed layouts.
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short unk22;int velocity;unsigned char distance,done;unsigned short unk2A;};
void sub_00000001403E5120(Unit*,int,ModeChange*); // 0x1403E5120
// iblis: differs actual source48B ModeChange layout with equivalent Unit prefix.
void sub_00000001403E4A40(Game*,ModeChange*,int); // 0x1403E4A40
// iblis: differs equivalent partial Game identity and actual48B ModeChange.
struct Placeholder{};struct BoundArgs{Game*game;Placeholder unit;};struct Callback{const void*vtable;void(*function)(Unit*,Game*);BoundArgs args;};
extern const char g_0000000141732CA8; // 0x141732CA8
void sub_00000001403D9010(Unit*,Game*); // 0x1403D9010
// iblis: differs equivalent actual Unit/Game identities; canonical actual twoformals retained.
// Complete primary MinionCallback_KillMinion establishes ordinary callback role; address-only no body/clobber claim.
void sub_0000000140339F30(Unit*,Callback*); // 0x140339F30
// Complete source ExecuteCallbackOnMinions role, current typed bind callback object pointer; no visitor body claim.
// Full MonsterUnique.cpp1258 source; current callable capture uses actual empty unit placeholder and game pointer, no forced padding.
// 0x1403D9090
void sub_00000001403D9090(Game*g,Unit*u,int mod,int unique){if(!u||u->mode!=0)return;if(u->type!=1||!u->data)return;auto ai=u->data->ai;if(!ai||!ai->game)return;Unit*owner=sub_00000001403772D0(ai->game,ai->ownerType,ai->ownerId);if(!owner)return;BoundArgs args;args.game=g;Callback visit;visit.function=sub_00000001403D9010;visit.args=args;visit.vtable=&g_0000000141732CA8;sub_0000000140339F30(u,&visit);if(owner->type==1){AI*a=owner->data?owner->data->ai:nullptr;a->ownerId=-1;a->flags&=0xFFFC;a->ownerType=1;a->game=g;}if(owner==u||owner->type!=1)return;ModeChange info;sub_00000001403E5120(owner,0,&info);sub_00000001403E4A40(g,&info,1);}

