#include "D2Assert.h"
struct Unit3DFEE0{int type;char p[0xC];void* data;char p2[0x20];void* path;};
struct Input3DFEE0{char p[8];int x,y;};
void sub_000000014026CC80(void*,int); // 0x000000014026CC80
// Non-original field-address integer model retains observed wrap-to-null tests of physical missile-data offsets.
__forceinline int* Field3DFEE0(Unit3DFEE0* u,unsigned long long offset){if(u&&u->type==3&&u->data)return (int*)((unsigned long long)u->data+offset);return nullptr;}
__forceinline void SetX3DFEE0(Unit3DFEE0* unit,int value){if(auto p=Field3DFEE0(unit,0x30))*p=value;}
__forceinline void SetY3DFEE0(Unit3DFEE0* unit,int value){if(auto p=Field3DFEE0(unit,0x34))*p=value;}
// 0x00000001403DFEE0
void sub_00000001403DFEE0(Input3DFEE0* input,Unit3DFEE0** pointer){auto unit=*pointer;SetX3DFEE0(unit,input->x);SetY3DFEE0(unit,input->y);D2_ASSERT(unit);D2_ASSERT(unit->type!=5);if(unit->path)sub_000000014026CC80(unit->path,0x1000);}
