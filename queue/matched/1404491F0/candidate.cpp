// Non-original minimal monster/game prefixes; real linked-monster getter ABIs retained.
struct Game{char p[0x106];unsigned char version;};struct MonsterData{char p[0x1a];unsigned char flags;char p1b[0xf];short special;};struct Unit{int type,classId;char p8[8];MonsterData* monster;char p18[0x1a5];unsigned char version;};struct Record_1400670E0{char p[0x62];unsigned char low,high;char tail[0x198];};struct MonStatsRecord_140273F80{char p[0x3C];int expression;char tail[4];};
bool sub_0000000140239DF0(Unit*); // 0x0000000140239DF0
// iblis: differs same observed prefix as Unit_0000000140239DF0.
unsigned sub_00000001402EF9B0(Game*,Unit*); // 0x00000001402EF9B0
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
MonStatsRecord_140273F80* sub_0000000140273F80(unsigned char,short); // 0x0000000140273F80
MonStatsRecord_140273F80* sub_0000000140274000(unsigned char,int); // 0x0000000140274000
int sub_000000014028DAE0(unsigned char,Unit*,void*,int); // 0x000000014028DAE0
// iblis: differs same unit ABI prefix as canonical Unit_140297AC0.
void sub_00000001403BC5D0(Game*,Unit*,void*,void*,int); // 0x00000001403BC5D0
// 0x00000001404491F0
void sub_00000001404491F0(Game* game,Unit* target,void* unused,void* arg4,void* arg5){if(!sub_0000000140239DF0(target))return;unsigned score=sub_00000001402EF9B0(game,target);int id=-1;if(target)id=target->classId;auto record=sub_00000001400670E0(game->version,id);if(!record)return;unsigned chance=((unsigned)record->high+record->low)/2;if(target&&target->type==1){auto data=target->monster;MonStatsRecord_140273F80* stats;if(data&&(data->flags&2))stats=sub_0000000140274000(target->version,data->special);else stats=sub_0000000140273F80(target->version,(unsigned short)target->classId);if(stats&&stats->expression!=-1){auto value=(unsigned)sub_000000014028DAE0(game->version,target,target,stats->expression);chance=value<20?value:20;}}if(score<chance)sub_00000001403BC5D0(game,target,arg4,arg5,1);}
