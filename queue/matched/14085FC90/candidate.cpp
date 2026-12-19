struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_85FC90{void*data;unsigned long long size;long long capacity;char pad18[8];void Clear(){if(capacity>=0){auto old=data;sub_0000000140BB4BD0()->Free(old);data=nullptr;}}};
struct Object_85FC90{virtual void Destroy(int);char pad8[8];bool active;char pad11[15];Buffer_85FC90 first;char pad40[32];Buffer_85FC90 second,third,fourth;};
// Non-original inferred four-buffer lifecycle prefix; destruction order and null publication follow the original.
// 0x000000014085FC90
void sub_000000014085FC90(Object_85FC90*p){p->fourth.Clear();p->third.Clear();p->second.Clear();p->first.Clear();if(p->active)p->Destroy(0);p->active=false;}
