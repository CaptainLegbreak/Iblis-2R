// Full primary a1q6.cpp593 SetPrimaryGoalDone, independent exact partycallback42AF30 binding.
#include "D2Assert.h"
struct Unit{int type;int classId;unsigned id;};
struct Flags{unsigned char*buffer;};
struct GUIDs{int ids[32];unsigned short count;};
struct Quest{int id;char gap4[0x1C];GUIDs first,second,third;char gap1ac[0x164];Quest*next;};
struct Control{Quest*first;};
struct Game{char gap0[0x106];unsigned char version;char gap107[0x20D1];Control*control;};
struct Level{char gap0[0x1F8];int id;};
struct RoomEx{char gap0[0x90];Level*level;};
struct Room{char gap0[0x18];RoomEx*extra;};
Flags* sub_000000014030DF30(Game*,Unit*); // 0x14030DF30
Room* UNITS_GetRoom(Unit*); // 0x14027EBF0
unsigned char sub_00000001402593D0(unsigned char,int); // 0x1402593D0
void sub_000000014042AB10(Game*,Unit*,Flags*); // 0x14042AB10
static const unsigned Masks[8]={1,2,4,8,16,32,64,128};
inline int BitState(unsigned char*bits,int bit){return bits[bit>>3]&Masks[bit&7];}
inline int Bit(Flags*f,int bit){return BitState(f->buffer,96+bit)!=0;}
inline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
inline int HasGUID(GUIDs*g,int id){for(int i=0;i<g->count;++i)if(g->ids[i]==id)return 1;return 0;}
__forceinline void AddGUID(GUIDs*g,int id){if(g->count>=32)return;if(HasGUID(g,id))return;g->ids[g->count]=id;++g->count;}
// Labelled unsigned GUID representation, same equality bits as primary nullable id.
inline unsigned UnitGUID(Unit*u){if(!u)return ~0u;return u->id;}
// 0x14042AD20
void ACT1Q6_UnitIterate_SetPrimaryGoalDone(Game*g,Unit*u){auto flags=sub_000000014030DF30(g,u);D2_ASSERT(flags);if(Bit(flags,0)==1||Bit(flags,1)==1)return;auto room=UNITS_GetRoom(u);if(!room)return;int level=room->extra->level->id;if(!level||sub_00000001402593D0(g->version,level)!=0)return;auto quest=GetQuest(g,6);int id=(int)UnitGUID(u);AddGUID(&quest->first,id);AddGUID(&quest->second,id);AddGUID(&quest->third,id);sub_000000014042AB10(g,u,flags);}
