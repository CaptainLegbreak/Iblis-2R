#include "D2Assert.h"
struct Room;struct Unit;struct Seed{union{struct{unsigned low,high;};unsigned long long whole;};};struct Game{char u0[0x106];unsigned char version;char u107[0x20c9];Seed*objects;};struct Context{Game*game;Unit*object;Unit*player;Seed*seed;int index;};
struct Tables{char u0[0xf98];int count;};struct Slot{Tables*tables;void*other;};extern Slot g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs the same object under the type this unit uses
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same actual gameplay Unit/Room pointer prefixes, partial names only; canonical physical pointer ABI unchanged.
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) unsigned short TrapId(Context*); // 0x0000000140336F00
// iblis: differs the same object under the type this unit uses
__declspec(noalias) void SpawnTrap(Context*,short); // 0x00000001403E6F90
// Actual canonical submittedSpawnTrap two-input ABI embeds mode8; full ordinary source body remainsopaque.
inline unsigned long long Random(Seed*s){unsigned long long n=s->high+0x6ac690c5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->count;}
// Full primaryObjMode2095/anchoredTrap8_9; actual region lookup simply returns game ObjectControl, but preserves original GetRoom call.
// Original primary int count and loop preserved. Fresh source hypothesis: full64 API with labelled equivalent split high/low state publication; primary D2Seed.h39 proves full64 result, replacing earlier truncated return/two-field API.
// 0x1403E70B0
void D2GAME_OBJECTS_TrapHandler8_9(Game*game,Unit*unit){Context op;UNITS_GetRoom(unit);op.seed=game->objects;op.object=unit;op.game=game;const int count=(Random(op.seed)&1)+1;op.player=nullptr;short id=TrapId(&op);if(id>=0&&id<Count(game->version)){for(int i=0;i<count;++i)SpawnTrap(&op,id);}}
