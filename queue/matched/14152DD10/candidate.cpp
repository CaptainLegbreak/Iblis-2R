// Ported by tools/clone_port.py from the verified 0x000000014152C9E0 (sub_000000014152C9E0): the same code once relocations are masked.

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
struct Callable_14152C9E0{virtual void Destroy(int);};
struct TaggedCallable_14152C9E0{Tagged14005F1C0 tag;~TaggedCallable_14152C9E0(){auto bits=tag.nValue;Callable_14152C9E0* p=(bits&1)?reinterpret_cast<Callable_14152C9E0*>(bits&~1ULL):reinterpret_cast<Callable_14152C9E0*>(&tag);if(p){p->Destroy(0);sub_000000014005EF70(&tag);}}};
struct Buffer_14152C9E0{void* pData;unsigned long long nSize;long long nCapacity;~Buffer_14152C9E0(){if(nCapacity>=0){void* p=pData;sub_0000000140B3AC60()->Free(p);pData=nullptr;}}};
struct State_14152C9E0{Buffer_14152C9E0 first,second;char unknown30[0x20];TaggedCallable_14152C9E0 callback;};
extern State_14152C9E0 g_0000000141C1DDC0; // 0x0000000141C1DDC0
// 0x000000014152DD10
void sub_000000014152DD10(){g_0000000141C1DDC0.~State_14152C9E0();}
