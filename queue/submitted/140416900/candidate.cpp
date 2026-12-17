struct Record_1400F94C0;struct StatList;struct StatRecord;
struct Unit416900{int type;int cls;int id;int mode;void* data;char p[0x70];StatList* stats;char p2[0x12D];unsigned char version;};
struct Player416900{char p[0xF0];void* relations;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250EA0(StatList*,int,StatRecord*); // 0x0000000140250EA0
void sub_0000000140442B60(void*,Unit416900*,Unit416900*); // 0x0000000140442B60
void sub_0000000140415D50(void*,int,int); // 0x0000000140415D50
// Non-original unit/player prefixes, observed level threshold and relation update calls.
// 0x0000000140416900
void sub_0000000140416900(void* game,Unit416900* a,Unit416900* b){if(b==a)return;if(!a)return;auto rec=sub_00000001400F94C0(a->version,12);if(!rec)return;if(!a->stats)return;if(sub_0000000140250EA0(a->stats,0xC0000,(StatRecord*)rec)<9)return;sub_0000000140442B60(game,b,a);sub_0000000140442B60(game,a,b);int id=-1;if(b)id=b->id;auto relation=a->type==0?((Player416900*)a->data)->relations:nullptr;sub_0000000140415D50(relation,id,3);}
