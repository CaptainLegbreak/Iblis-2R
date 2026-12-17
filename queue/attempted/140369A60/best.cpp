#include "D2Assert.h"
struct Game{char pad[0x104];unsigned char difficulty;};struct Holder{unsigned char*data;};struct QuestBits{void*unknown;Holder*holder;};struct PlayerData{char pad[0xa8];QuestBits*bits[1];};struct D2UnitStrc{int dwUnitType;char pad4[0xc];PlayerData*data;};
struct QuestMap{unsigned short id;char pad2[2];int bit;};
extern const QuestMap g_00000001419F0990[35]; // 0x00000001419F0990
struct BitMask{unsigned char value;char pad[3];};
extern const BitMask g_000000014165ABB0[8]; // 0x000000014165ABB0
// 0x0000000140369A60
void sub_0000000140369A60(Game*game,D2UnitStrc*player,const unsigned short*ids,int count){D2_ASSERT(player);D2_ASSERT(player->dwUnitType==0);long long n=count;if(count>0){auto bits=player->data->bits[game->difficulty];long long i=0;do{int found=0;for(long long j=0;j<35;++j)if(g_00000001419F0990[j].id==ids[i]){found=g_00000001419F0990[j].bit;break;}long long bit=found;bits->holder->data[bit>>3]|=g_000000014165ABB0[bit&7].value;}while(++i<n);}}
