struct D2UnitStrc{int type,classId;};
struct D2GameStrc;
struct D2QuestDataStrc;
struct D2TextHeaderStrc;
struct Args{D2GameStrc* game;void* pad;D2UnitStrc* npc;D2UnitStrc* player;void* pad2;D2TextHeaderStrc* text;};
int sub_0000000140386030(D2UnitStrc*,D2GameStrc*,unsigned short); // 0x140386030
// iblis: differs Actual independently EQUAL submitted386030 defines unsigned-short key; older int declaration is a caller view. This caller forwards the observed low16 NPC ID.
void QUESTS_InitScrollTextChain(D2QuestDataStrc*,D2TextHeaderStrc*,unsigned short,int); // 0x140365F90
// non-original: minimal class-ID prefix view of the two observed unit arguments; complete unit hierarchy is not reconstructed.
// 0x140386210
void sub_0000000140386210(D2QuestDataStrc* quest,Args* args){int npc=-1;if(args->npc)npc=args->npc->classId;int player=-1;if(args->player)player=args->player->classId;int first=8,second=8;switch((short)npc){case 512:case 520:break;case 513:first=4;second=1;break;case 514:first=6;second=2;break;case 515:first=5;second=3;break;default:return;}if(!sub_0000000140386030(args->player,args->game,(unsigned short)npc)){if(player==first)QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,1);else if(player==second)QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,2);else QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,0);}}
