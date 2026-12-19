struct Unit;
int GetItemCode(Unit*); // 0x14026E470
struct Quest;
struct Quests{Quest* first;};
// non-original: volatile quest-control view retains observed independent lookup snapshots.
struct Game{char pad[0x101];unsigned char mode;char pad2[0x20d6];Quests* volatile quests;};
struct Quest{char pad[8];Game* game;char pad2;unsigned char active;char pad3[0x12];unsigned char enabled;char pad4[9];unsigned char flag;char pad5;unsigned char changed;char pad6[3];int result;char tail[0x2d8];Quest* next;};
struct State{int id;char pad[4];Game* game;char pad2[0x28];int staff,horadric,cube,amulet;bool needStaff,needCube;char pad3;bool done;};
struct Event{char pad[0x10];Unit* unit;};
inline Quest* Find(Game* game,int id){auto control=game->quests;if(!control)return nullptr;for(auto q=control->first;q;q=q->next)if(*reinterpret_cast<int*>(q)==id)return q;return nullptr;}
inline bool EnabledQuest(Game* game){auto q=Find(game,10);return q&&q->enabled;}
// 0x14040B580
void sub_000000014040B580(State* state,Event* event){switch(GetItemCode(event->unit)){case 0x2066736d:--state->staff;break;case 0x20706976:--state->amulet;break;case 0x20747368:--state->horadric;break;case 0x20786f62:--state->cube;break;}if(state->done||state->horadric)return;if(!((state->needCube&&state->cube==0)||(state->amulet==0&&EnabledQuest(state->game))||(state->needStaff&&state->staff==0)))return;auto q=Find(state->game,13);if(q&&q->active&&q->flag!=1){q->result=(q->game->mode!=3)+8;q->changed=1;}state->done=true;}
