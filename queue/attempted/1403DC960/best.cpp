struct Game;struct Unit;struct AI{char gap[0x38];unsigned short flags;char gap3A[0x26];Game*game;int ownerId,ownerType;};struct MonsterData{char gap[0x38];AI*ai;};struct Unit{int type,classId,id,mode;MonsterData*data;};
Unit*sub_000000014032BC80(Game*,int,int); // 0x14032BC80
// iblis: differs equivalent actual Unit/Game identities, partial consumed layouts.
struct ModeChange{int mode;Unit*unit;Unit*target;int x,y;unsigned char direction,event;unsigned short unk22;int velocity;unsigned char distance,done;unsigned short unk2A;};
void sub_000000014038CB80(Unit*,int,ModeChange*); // 0x14038CB80
// iblis: differs actual source48B ModeChange layout with equivalent Unit prefix.
void sub_000000014038C4A0(Game*,ModeChange*,int); // 0x14038C4A0
// iblis: differs equivalent partial Game identity and actual48B ModeChange.
struct Placeholder{};struct BoundArgs{Game*game;Placeholder unit;};struct Callback{const void*vtable;void(*function)(Unit*,Game*);BoundArgs args;};
extern const char g_0000000141646970; // 0x141646970
void sub_00000001403DC8E0(Unit*,Game*); // 0x1403DC8E0
// iblis: differs equivalent actual Unit/Game identities; canonical actual twoformals retained.
// Complete primary MinionCallback_KillMinion establishes ordinary callback role; address-only no body/clobber claim.
void sub_00000001402EF4D0(Unit*,Callback*); // 0x1402EF4D0
// Complete source ExecuteCallbackOnMinions role, current typed bind callback object pointer; no visitor body claim.
// Full MonsterUnique.cpp1258 source; current callable capture uses actual empty unit placeholder and game pointer, no forced padding.
// 0x1403DC960
void sub_00000001403DC960(Game*g,Unit*u,int mod,int unique){if(!u||u->mode!=0)return;if(u->type!=1||!u->data)return;auto ai=u->data->ai;if(!ai||!ai->game)return;Unit*owner=sub_000000014032BC80(ai->game,ai->ownerType,ai->ownerId);if(!owner)return;BoundArgs args;args.game=g;Callback visit;visit.function=sub_00000001403DC8E0;visit.args=args;visit.vtable=&g_0000000141646970;sub_00000001402EF4D0(u,&visit);if(owner->type==1){AI*a=owner->data?owner->data->ai:nullptr;a->ownerId=-1;a->flags&=0xFFFC;a->ownerType=1;a->game=g;}if(owner==u||owner->type!=1)return;ModeChange info;sub_000000014038CB80(owner,0,&info);sub_000000014038C4A0(g,&info,1);}

