// Non-original minimal monster/game prefixes; real linked-monster getter ABIs retained.
struct Game{char p[0x106];unsigned char version;};struct MonsterData{char p[0x1a];unsigned char flags;char p1b[0xf];short special;};struct Unit{int type,classId;char p8[8];MonsterData* monster;char p18[0x1a5];unsigned char version;};struct Record_14006CAE0{char p[0x62];unsigned char low,high;char tail[0x198];};struct MonStatsRecord_1402BBF90{char p[0x70];int expression;char tail[4];};
bool sub_0000000140280D90(Unit*); // 0x0000000140280D90
// iblis: differs same observed prefix as Unit_0000000140280D90.
unsigned sub_000000014033A600(Game*,Unit*); // 0x000000014033A600
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
MonStatsRecord_1402BBF90* sub_00000001402BBF90(unsigned char,short); // 0x00000001402BBF90
MonStatsRecord_1402BBF90* sub_00000001402BC010(unsigned char,int); // 0x00000001402BC010
int sub_00000001402C20E0(unsigned char,Unit*,void*,int); // 0x00000001402C20E0
// iblis: differs same unit ABI prefix as canonical Unit_140297AC0.
void sub_0000000140414A50(Game*,Unit*,void*,void*,int); // 0x0000000140414A50
// 0x0000000140494AD0
void sub_0000000140494AD0(Game* game,Unit* target,void* unused,void* arg4,void* arg5){if(!sub_0000000140280D90(target))return;unsigned score=sub_000000014033A600(game,target);int id=-1;if(target)id=target->classId;auto record=sub_000000014006CAE0(game->version,id);if(!record)return;unsigned chance=((unsigned)record->high+record->low)/2;if(target&&target->type==1){auto data=target->monster;MonStatsRecord_1402BBF90* stats;if(data&&(data->flags&2))stats=sub_00000001402BC010(target->version,data->special);else stats=sub_00000001402BBF90(target->version,(unsigned short)target->classId);if(stats&&stats->expression!=-1){auto value=(unsigned)sub_00000001402C20E0(game->version,target,target,stats->expression);chance=value<20?value:20;}}if(score<chance)sub_0000000140414A50(game,target,arg4,arg5,1);}

