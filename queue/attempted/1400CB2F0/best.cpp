#include "D2Assert.h"
// Complete primary UnitMode.cpp365 UpdateUnit, including inlined Object.cpp1298 dispatch.
// All existing lookup/expiry/sender APIs remain opaque; no protocol or protected implementation is included.
struct ObjectRow{char prefix[0x15F];unsigned char clientFn;};
struct ObjectData{ObjectRow*record;};
struct Unit{unsigned type;unsigned classId;int id,mode;ObjectData*data;char gap18[0x10C];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct Settings{char prefix[0x18];float delta;};
extern Settings*g_settings; // 0x141E11688
extern int g_playerId; // 0x141EBE5EC
Unit* FindClient(int,int); // 0x14006DD30
Unit* FindServer(int,int); // 0x14006E4F0
void RemoveServer(int,int); // 0x14006EEE0
Unit* Player(int); // 0x140073B10
void ItemFrame(Unit*); // 0x1400BF170
void Motion(Unit*,float); // 0x1400C9CD0
void MonsterFrame(Unit*); // 0x1400D0490
void Overlays(Unit*,float); // 0x1400DEC40
void ObjectFrame(Unit*,float); // 0x1400E5580
void PlayerFrame(Unit*); // 0x1400EF0C0
void ProcessPending(Unit*); // 0x1401044D0
void MissileFrame(Unit*); // 0x14012FD50
void ModeSound(Unit*); // 0x1401425C0
void Send(unsigned char,int,int); // 0x1401488E0
void Expiration(void*,int,float); // 0x1402551C0
ObjectRow* Record(unsigned char,unsigned); // 0x14029C050
using ObjectCallback=char(*)(Unit*);
extern ObjectCallback g_objectCallbacks[19]; // 0x141607760
__forceinline int Type(Unit*u){return u?(int)u->type:6;}
__forceinline int Id(Unit*u){return u?u->id:-1;}
__forceinline int Deferred(Unit*u){if(!u)return 0;return(u->flags>>23)&1;}
__forceinline int Queued(Unit*u){if(!u)return 0;return(u->flagsEx>>5)&1;}
__forceinline int Server(Unit*u){if(!u)return 0;return(u->flags>>21)&1;}
__forceinline char ObjectFunction(Unit*u){unsigned char index=Record(u->version,u->classId)->clientFn;D2_ASSERT(index<19);if(index)return g_objectCallbacks[index](u);return true;}
__forceinline void UpdateObject(Unit*u){ObjectFrame(u,g_settings->delta);if(u->data->record->clientFn<=3||ObjectFunction(u))ModeSound(u);}
// Current delta forwarding, opcode43 and fixed19 table are local modern adaptations of the identified routine.
// 0x1400CB2F0
void sub_00000001400CB2F0(Unit*u){if(Player(g_playerId)!=u&&Deferred(u)){if(Queued(u)){int id=Id(u),type=Type(u);Send(0x43,type,id);u->flags&=0xFF7FFFFF;u->flagsEx&=0xFFFFFFDF;}if(Server(u))RemoveServer(Id(u),Type(u));return;}Expiration(u,0,g_settings->delta);Motion(u,g_settings->delta);int id,type,server;if(!u){id=-1;type=6;server=0;}else{server=(u->flags>>21)&1;type=u->type;id=u->id;}Overlays(u,g_settings->delta);switch(u->type){case 0:PlayerFrame(u);break;case 1:MonsterFrame(u);break;case 2:UpdateObject(u);break;case 3:MissileFrame(u);break;case 4:ItemFrame(u);break;}auto found=server?FindServer(id,type):FindClient(id,type);if(found)ProcessPending(found);}


