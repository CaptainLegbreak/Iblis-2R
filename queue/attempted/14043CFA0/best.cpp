#include "D2Assert.h"
struct Quest{int id;char pad[0x304];bool(*active)(Quest*);Quest* next;};
struct Quests{Quest* first;};
struct Game{char pad[0x21d8];Quests* quests;};
struct State{void* pad;Game* game;unsigned char pad2,active;char pad3[2];unsigned char phase;char pad4[3];int id;};
inline Quest* Find(Game* game,int id){auto quests=game->quests;D2_ASSERT(id>=0);if(!quests)return nullptr;for(auto quest=quests->first;quest;quest=quest->next)if(quest->id==id)return quest;return nullptr;}
// 0x14043CFA0
bool sub_000000014043CFA0(State* state){if(state->phase!=5&&state->active)return true;auto quest=Find(state->game,state->id);bool result;if(quest)result=quest->active(quest);else result=false;auto second=Find(state->game,17);if(second){if(second->active(second)||result)return true;return false;}return result;}
