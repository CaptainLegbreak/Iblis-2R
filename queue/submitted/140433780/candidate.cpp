// Full a4q2.cpp570 SetQuestCompleted; exact433870/433D30 caller role.
#include "D2Assert.h"
struct D2BitBufferStrc {unsigned char*pBuffer;};
struct D2ClientStrc;
struct PlayerData {char pad[0xF0];D2ClientStrc*client;};
struct D2UnitStrc {unsigned type;char pad4[12];PlayerData*data;};
struct Quest {int id;char pad4[0x3C];int playerCount;char pad44[0x2CC];Quest*next;};
struct Control {Quest*first;};
struct D2GameStrc {char pad0[0x104];unsigned char difficulty;char pad105;unsigned char version;char pad107[0x20D1];Control*quests;};
void sub_00000001402CA880(D2BitBufferStrc*,int); // 0x00000001402CA880
void sub_00000001403333B0(D2ClientStrc*,int,int); // 0x00000001403333B0
inline void Set(D2BitBufferStrc*f,int quest,int flag){D2_ASSERT(f);static const int masks[8]={1,2,4,8,16,32,64,128};int bit=16*quest+flag;f->pBuffer[bit>>3]|=masks[bit&7];}
inline D2ClientStrc*Client(D2UnitStrc*u){if(u&&u->type==0)return u->data->client;return nullptr;}
inline Quest*GetQuest(D2GameStrc*g,int id){if(!g->quests)return nullptr;for(Quest*q=g->quests->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
// 0x0000000140433780
void sub_0000000140433780(D2GameStrc*g,D2UnitStrc*u,D2BitBufferStrc*f){
 Set(f,26,13);Set(f,26,0);sub_00000001402CA880(f,26);
 if(g->version==1){Set(f,26,6);Set(f,26,7);const int difficulty=g->difficulty;sub_00000001403333B0(Client(u),4,difficulty);}
 Quest*q=GetQuest(g,23);if(q)++q->playerCount;
}
