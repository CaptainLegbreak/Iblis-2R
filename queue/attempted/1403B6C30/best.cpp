#include <utility>
struct Game3B6C30;struct Unit3B6C30{int type,classId,id;};
struct Identity3B6C30{int first,second;Identity3B6C30()=default;Identity3B6C30(const Identity3B6C30& p):first(p.first),second(p.second){}};
using Event3B6C30=int(*)(Game3B6C30*,int,Unit3B6C30*,Unit3B6C30*,void*,int,int,int,Identity3B6C30);
extern Event3B6C30 g_000000014164C5B0[41]; // 0x000000014164C5B0
long long sub_00000001403C9BB0(Game3B6C30*,Unit3B6C30*,int,int,int,int,Event3B6C30,void*,void*,Unit3B6C30*); // 0x00000001403C9BB0
// Non-original minimal unit identity and typed event dispatch model; nontrivial identity copy models the observed indirect eight-byte argument; original typename/constructor identity is not established.
// 0x00000001403B6C30
long long sub_00000001403B6C30(Game3B6C30* game,Unit3B6C30* unit,int event,int value,int a,int b,int index,void* c,void* d,Unit3B6C30* target){if((unsigned)index>40)return 0;auto fn=g_000000014164C5B0[index];if(!fn)return 0;if(event==14){Identity3B6C30 identity;if(!target){identity.first=6;identity.second=-1;}else{identity.first=target->type;identity.second=target->id;}return fn(game,14,unit,target,0,value,a,b,identity);}return sub_00000001403C9BB0(game,unit,event,value,a,b,fn,c,d,target);}

