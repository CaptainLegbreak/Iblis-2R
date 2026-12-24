struct D2QuestDataStrc;struct D2TextHeaderStrc;struct Unit{int type,id;};struct Game;struct Args{Game* game;void* pad;Unit* npc;Unit* player;void* pad2;D2TextHeaderStrc* text;};
int sub_000000014033A7B0(Unit*,Game*,unsigned short); // 0x14033A7B0
// iblis: differs The independently submitted386030 definition takes an unsigned-short quest key; older caller declaration used int. Partial Unit/Game aliases name the same observed pointers.
void QUESTS_InitScrollTextChain(D2QuestDataStrc*,D2TextHeaderStrc*,unsigned short,int); // 0x14031AB20
// Adapted from D2MOO ACT3Intro_Callback00_NpcActivate; D2R dispatches a short NPC ID and uses invalid class8.
// 0x1403EAF70
void sub_00000001403EAF70(D2QuestDataStrc* quest,Args* args){int npc=-1;if(args->npc)npc=args->npc->id;int player=-1;if(args->player)player=args->player->id;int selected=8;switch((short)npc){case 254:selected=2;break;case 264:selected=4;break;case 252:selected=0;break;case 255:selected=3;break;case 245:case 297:break;default:return;}if(sub_000000014033A7B0(args->player,args->game,(unsigned short)npc))return;if(player==selected){QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,1);}else{QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,0);}}
