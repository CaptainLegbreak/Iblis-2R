struct D2UnitStrc{int type,classId;};
struct D2GameStrc;
struct D2QuestDataStrc;
struct D2TextHeaderStrc;
struct Args{D2GameStrc* game;void* pad;D2UnitStrc* npc;D2UnitStrc* player;void* pad2;D2TextHeaderStrc* text;};
int sub_000000014033A7B0(D2UnitStrc*,D2GameStrc*,unsigned short); // 0x14033A7B0
// iblis: differs Actual independently EQUAL submitted386030 defines unsigned-short key; older int declaration is a caller view. This caller forwards the observed low16 NPC ID.
void QUESTS_InitScrollTextChain(D2QuestDataStrc*,D2TextHeaderStrc*,unsigned short,int); // 0x14031AB20
// non-original: minimal class-ID prefix view of the two observed unit arguments; complete unit hierarchy is not reconstructed.
// 0x1403C7BF0
void sub_00000001403C7BF0(D2QuestDataStrc* quest,Args* args){int npc=-1;if(args->npc)npc=args->npc->classId;int player=-1;if(args->player)player=args->player->classId;int expected;switch((short)npc){case 147:expected=2;break;case 148:expected=1;break;case 150:expected=0;break;case 154:expected=4;break;default:return;}if(!sub_000000014033A7B0(args->player,args->game,(unsigned short)npc)){if(player==expected)QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,1);else QUESTS_InitScrollTextChain(quest,args->text,(unsigned short)npc,0);}}
