struct Unit{int type;int cls;int id;};
struct Quest43BF10{int id;char p[0xD];unsigned char active;char p2[0x10];unsigned short state;unsigned char busy;char p3[3];int x,y;char p4[8];unsigned char seen;char p5[0xB];int monster;char p6[0x2C8];Quest43BF10* next;};
struct Game{char p[0x21D8];Quest43BF10** quests;};
struct Context43BF10{Game* game;Unit* unit;void* room;char p[0x10];int x,y;};
struct UnusedSlot43BF10{};
void sub_000000014027F320(Unit*,int); // 0x000000014027F320
Unit* sub_00000001403DB9C0(Game*,void*,Unit*,int,int,UnusedSlot43BF10,UnusedSlot43BF10,UnusedSlot43BF10,unsigned short); // 0x00000001403DB9C0
// Non-original physical quest prefix and empty ABI slot models for independently inspected unused callee slots6-8; original types unknown.
// 0x000000014043BF10
void sub_000000014043BF10(Context43BF10* context){auto list=context->game->quests;Quest43BF10* quest=nullptr;if(list){quest=*list;while(quest&&quest->id!=17)quest=quest->next;}if(!quest||!quest->active){sub_000000014027F320(context->unit,2);return;}quest->seen=1;quest->x=context->x;quest->y=context->y;if((quest->state>>8)&&!(quest->state&255)){quest->busy=1;auto monster=sub_00000001403DB9C0(context->game,context->room,nullptr,407,1,{},{},{},0);if(monster){quest->state=1;quest->monster=monster->id;}quest->busy=0;}}
