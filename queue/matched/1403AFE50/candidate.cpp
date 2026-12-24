
struct D2QuestDataStrc;struct D2TextHeaderStrc;struct Unit{int type,id;};struct Game;struct Args{Game* game;void* pad;Unit* npc;Unit* player;void* pad2;D2TextHeaderStrc* text;};
int sub_000000014033A7B0(Unit*,Game*,unsigned short); // 0x14033A7B0
// iblis: differs independently submitted386030 definition takes an unsigned-short quest key; older caller declares int. Partial Unit/Game views denote the same observed pointers.
void QUESTS_InitScrollTextChain(D2QuestDataStrc*,D2TextHeaderStrc*,unsigned short,int); // 0x14031AB20
// Actual D2MOO ACT2Intro_Callback00_NpcActivate source shape; D2R short NPC dispatch and invalid class8. Separate real scroll calls preserve the original post-flag-call condition phase.
// 0x1403AFE50
void sub_00000001403AFE50(D2QuestDataStrc*quest,Args*args){int npc=-1;if(args->npc)npc=args->npc->id;int player=-1;if(args->player)player=args->player->id;int index=8;switch((short)npc){case 199:index=2;break;case 200:index=4;break;case 210:index=0;break;case 178:index=3;break;case 177:index=1;break;case 175:case 198:case 202:break;default:return;}if(sub_000000014033A7B0(args->player,args->game,(unsigned short)npc))return;if(player==index){QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,1);}else{QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,0);}}

