struct Record_1400F94C0;struct StatList;struct StatRecord;
struct D2UnitStrc{int type;int cls;int id;int mode;void* data;char p[0x70];StatList* stats;char p2[0x12D];unsigned char version;};
struct Player416900{char p[0xF0];void* relations;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
struct Game_14041B130;
void sub_0000000140442B60(Game_14041B130* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOther);   // 0x0000000140442B60
void sub_0000000140415D50(void*,int,int); // 0x0000000140415D50
// Non-original unit/player prefixes, observed level threshold and relation update calls.
// 0x0000000140416900
void sub_0000000140416900(void* game,D2UnitStrc* a,D2UnitStrc* b){if(b==a)return;if(!a)return;auto rec=sub_00000001400F94C0(a->version,12);if(!rec)return;if(!a->stats)return;if(BaseStat(a->stats,0xC0000,(StatRecord*)rec)<9)return;sub_0000000140442B60((Game_14041B130*)game, b, a);sub_0000000140442B60((Game_14041B130*)game, a, b);int id=-1;if(b)id=b->id;auto relation=a->type==0?((Player416900*)a->data)->relations:nullptr;sub_0000000140415D50(relation,id,3);}
