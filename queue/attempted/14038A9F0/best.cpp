#include "D2Assert.h"
// Full ACT5Q3_ApplyResistanceReward/UpdateResistances, supplied a5q3.cpp271/1658.
// Exact3C5BC0 reward caller and complete current flow independently establish the role.
struct D2StatListStrc;
struct D2BitBufferStrc{unsigned char* pBuffer;};
struct PlayerData{char gap[0x40];D2BitBufferStrc*quests[3];};
struct D2UnitStrc{unsigned type,classId,id,mode;PlayerData*player;};
struct D2GameStrc{char gap[0x106];unsigned char version;};
D2StatListStrc* AllocState(unsigned,unsigned,int,unsigned); // 0x0000000140253420
void Post(D2UnitStrc*,D2StatListStrc*,int); // 0x0000000140253E30
int STATLIST_SetStatValue(unsigned char,D2StatListStrc*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014033BC50(D2UnitStrc*,unsigned short,int,D2UnitStrc*,unsigned short); // 0x000000014033BC50
// Notification API stays opaque; no packet construction is implemented here.
__forceinline PlayerData* UNITS_GetPlayerData(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==0);return u->player;}
__forceinline int QUESTRECORD_GetQuestState(D2BitBufferStrc*f,int quest,int state){D2_ASSERT(f);int bit=state+16*quest;return (f->pBuffer[bit>>3]&(1<<(bit&7)))!=0;}
__forceinline void ACT5Q3_UpdateResistances(D2GameStrc*g,D2UnitStrc*u,int value){
 auto list=AllocState(0,0,u?u->type:6,u?u->id:~0u);if(!list)return;
 Post(u,list,1);
 STATLIST_SetStatValue(g->version,list,39,value,0);
 STATLIST_SetStatValue(g->version,list,41,value,0);
 STATLIST_SetStatValue(g->version,list,43,value,0);
 STATLIST_SetStatValue(g->version,list,45,value,0);
 sub_000000014033BC50(u,39,value,u,0);
 sub_000000014033BC50(u,41,value,u,0);
 sub_000000014033BC50(u,43,value,u,0);
 sub_000000014033BC50(u,45,value,u,0);
}
// 0x000000014038A9F0
void ACT5Q3_ApplyResistanceReward(D2GameStrc*g,D2UnitStrc*u){
 if(g->version==1)return;
 int value=0;
 if(QUESTRECORD_GetQuestState(UNITS_GetPlayerData(u)->quests[0],37,7))value=10;
 if(QUESTRECORD_GetQuestState(UNITS_GetPlayerData(u)->quests[1],37,7))value+=10;
 if(QUESTRECORD_GetQuestState(UNITS_GetPlayerData(u)->quests[2],37,7))value+=10;
 if(value)ACT5Q3_UpdateResistances(g,u,value);
}
