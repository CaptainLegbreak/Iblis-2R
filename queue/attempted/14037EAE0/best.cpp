#include <cstdint>
#include "D2Assert.h"
struct Node{int id;char pad[0x14];Node* next;};
struct Player{char pad[0x88];Node* nodes;};
struct Unit{int type;char pad[4];int id;char pad2[4];Player* player;};
struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x1407D0100
struct Heap{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
extern char g_0000000141D0B100[]; // 0x141D0B100
// 0x14037EAE0
void sub_000000014037EAE0(void*,Unit* player,Unit* unit){D2_ASSERT(player);D2_ASSERT(player->type==0);Player* data=player->player;Node* previous=nullptr;// non-original: nullable input carrier retains source argument lifetime before its ID is read.
int id=static_cast<int>(reinterpret_cast<uintptr_t>(unit));if(!unit)id=-1;else{id=unit->id;if(player==unit)return;}Node* node=data->nodes;while(node){Node* next=node->next;if(node->id==id){if(previous)previous->next=next;else data->nodes=next;sub_00000001407D0100();reinterpret_cast<Heap*>(g_0000000141D0B100)->Free(node);return;}previous=node;node=next;}}
