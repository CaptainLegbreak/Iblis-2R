
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Callable_1415BB220{virtual void Destroy(int);};
struct TaggedCallable_1415BB220{Tagged14005F1C0 tag;~TaggedCallable_1415BB220(){auto bits=tag.nValue;Callable_1415BB220* p=(bits&1)?reinterpret_cast<Callable_1415BB220*>(bits&~1ULL):reinterpret_cast<Callable_1415BB220*>(&tag);if(p){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Buffer_1415BB220{void* pData;unsigned long long nSize;long long nCapacity;~Buffer_1415BB220(){if(nCapacity>=0){void* p=pData;sub_0000000140BB4BD0()->Free(p);pData=nullptr;}}};
struct State_1415BB220{Buffer_1415BB220 first,second;char unknown30[0x20];TaggedCallable_1415BB220 callback;};
extern State_1415BB220 g_0000000141D0CB80; // 0x0000000141D0CB80
// 0x00000001415BB220
void sub_00000001415BB220(){g_0000000141D0CB80.~State_1415BB220();}
