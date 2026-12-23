#include "D2Assert.h"
struct Game;struct Quest;struct Bits_1402CA820;struct Unit{int type,classId,id;};
struct Control{Quest*first;int pad8,initialized;Bits_1402CA820*flags;};
struct Game{char pad[0x21D8];Control*control;};
struct Extra{char pad[5];unsigned char spawned;char pad6[10];int ids[8],count,left;};
struct Quest{int id,pad4;Game*game;unsigned char act,notIntro,active,last,state;char pad15[7];unsigned char status;char pad1D[3];Extra extra;char pad58[0x2B8];Quest*next;};
using Iterate=int(*)(Game*,Unit*,void*);
void SUNIT_IterateUnitsOfType(Game*,int,Unit*,Iterate); // 0x0000000140378CE0
// iblis: differs equivalent ordinary game/unit prefix, full actual fourformals retained.
struct D2GameStrc;
struct D2UnitStrc;
int Status(D2GameStrc*, D2UnitStrc*); // 0x000000014043DB80
struct D2GameStrc;
struct D2UnitStrc;
int Update(D2GameStrc*, D2UnitStrc*, long long); // 0x000000014043D940
int sub_00000001402CA820(Bits_1402CA820*,int,int); // 0x00000001402CA820
void QUESTS_StateDebug(Quest*,int); // 0x0000000140367AF0
// iblis: differs equivalent actual quest prefix, only two retail used formals; opaque unchanged diagnostic dependency.
// Actual primary QUESTS.cpp lookup and UnitIterate helpers, current x64 fields.
inline int UnitId(Unit*u){if(!u)return -1;return u->id;}
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto*q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline void UnitIterate(Quest*q,int state,Unit*u,Iterate callback,bool iterate){q->last=(unsigned char)state;if(iterate){D2_ASSERT(callback);SUNIT_IterateUnitsOfType(q->game,0,u,callback);}}
inline int Global(Game*g,int id,int flag){D2_ASSERT(g->control->initialized);return sub_00000001402CA820(g->control->flags,id,flag);}
// Non-original equivalent switch spells the primary final state4/5 branch without changing the diagnostic dependency.
// Actual Codex a3q5.cpp582/005BB550 +supportedunpaired5E98C0, source-identified council registration. No network/protection body reconstruction.
// 0x000000014043E3A0
void ACT3Q5_SpawnCouncil(Game*game,Unit*unit){auto q=GetQuest(game,19);if(!q||!q->notIntro)return;auto ex=&q->extra;ex->spawned=1;if(ex->count>=6)return;const int id=UnitId(unit);for(int i=0;i<ex->count;++i)if(ex->ids[i]==id)return;ex->ids[ex->count]=id;++ex->count;ex->left=ex->count;if(q->state<=1){if(q->last!=1){q->status=0;UnitIterate(q,1,nullptr,reinterpret_cast<int(*)(Game*, Unit*, void*)>(Status),true);}}else{if(q->last!=3){q->status=0;UnitIterate(q,3,nullptr,reinterpret_cast<int(*)(Game*, Unit*, void*)>(Status),true);}}if(Global(q->game,17,13)==1){QUESTS_StateDebug(q,4);SUNIT_IterateUnitsOfType(q->game,0,nullptr,reinterpret_cast<int(*)(Game*, Unit*, void*)>(Update));return;}QUESTS_StateDebug(q,5);SUNIT_IterateUnitsOfType(q->game,0,nullptr,reinterpret_cast<int(*)(Game*, Unit*, void*)>(Update));}
