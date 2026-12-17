#include <cstdint>
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x14005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long*,const unsigned long long*); // 0x14008F8C0
struct Payload{virtual void Destroy(int);};
// Slot40 capacity is independently proved by08F8C0 size<=28h/align<=8. Only initialized payload prefix is modelled here.
union Holder{Tagged14005F1C0 tag;unsigned char storage[40];Payload* Get(){return tag.bHeap?reinterpret_cast<Payload*>(tag.nValue&~1ULL):reinterpret_cast<Payload*>(this);}void Clear(){if(auto p=Get()){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Point{int x,y;Point(int yValue,int xValue):x(xValue),y(yValue){}};
struct Captured{const void* table;Point point;};
extern const void* g_0000000141733EA0[]; // 0x141733EA0
struct MissileData{char pad[12];short x,y;};
struct Unit{int type;char pad[12];MissileData* data;};
struct Target{char pad[0x158];Holder holder;};
inline MissileData* GetData(Unit* unit){if(!unit)return nullptr;if(unit->type!=3)return nullptr;return unit->data;}
inline int GetX(Unit* unit){auto data=GetData(unit);return data?data->x:0;}
inline int GetY(Unit* unit){auto data=GetData(unit);return data?data->y:0;}
// non-original: initialized external-vtable payload prefix; full callable class identity is unknown.
// 0x1403EFDF0
void sub_00000001403EFDF0(Unit* unit,Target* target){Point point(GetY(unit),GetX(unit));Holder temporary;auto capture=reinterpret_cast<Captured*>(&temporary);capture->point=point;capture->table=g_0000000141733EA0;target->holder.Clear();sub_000000014008F8C0(&target->holder.tag.nValue,&temporary.tag.nValue);temporary.Clear();}
