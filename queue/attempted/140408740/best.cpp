// iblis: std:c++17
struct D2QuestDataStrc;struct D2TextHeaderStrc;struct Unit{int type,id;};struct Game;struct Args{Game* game;void* pad;Unit* npc;Unit* player;void* pad2;D2TextHeaderStrc* text;};
int sub_0000000140386030(Unit*,Game*,unsigned short); // 0x140386030
void QUESTS_InitScrollTextChain(D2QuestDataStrc*,D2TextHeaderStrc*,unsigned short,int); // 0x140365F90
// 0x140408740
void sub_0000000140408740(D2QuestDataStrc* quest,Args* args){int player=-1,npc=-1;if(args->npc)npc=args->npc->id;if(args->player)player=args->player->id;int index=8;switch((short)npc){case 175:case 198:case 202:break;case 177:index=1;break;case 178:index=3;break;case 199:index=2;break;case 200:index=4;break;case 210:index=0;break;default:return;}int result=sub_0000000140386030(args->player,args->game,(unsigned short)npc);if(!result){if(player==index)++result;QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,result);}}
