struct Record_1400DD5D0;struct StatList;struct StatRecord;
struct D2UnitStrc{int type;int cls;int id;int mode;void* data;char p[0x70];StatList* stats;char p2[0x12D];unsigned char version;};
struct Player416900{char p[0xF0];void* relations;};
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
struct Game_1403C2B40;
void sub_00000001403F7510(Game_1403C2B40* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x00000001403F7510
void sub_00000001403BD740(void*,int,int); // 0x00000001403BD740
// Non-original unit/player prefixes, observed level threshold and relation update calls.
// 0x00000001403BE2F0
void sub_00000001403BE2F0(void* game,D2UnitStrc* a,D2UnitStrc* b){if(b==a)return;if(!a)return;auto rec=sub_00000001400DD5D0(a->version,12);if(!rec)return;if(!a->stats)return;if(BaseStat(a->stats,0xC0000,(StatRecord*)rec)<9)return;sub_00000001403F7510((Game_1403C2B40*)game, b, a);sub_00000001403F7510((Game_1403C2B40*)game, a, b);int id=-1;if(b)id=b->id;auto relation=a->type==0?((Player416900*)a->data)->relations:nullptr;sub_00000001403BD740(relation,id,3);}
