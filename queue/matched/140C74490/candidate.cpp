#include <new>
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AC178[]; // 0x00000001416AC178
struct Allocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
void* Object_1405FEA10(void*,void*,void*); // 0x00000001405FEA10
struct Object{const void* vptr;char base8[0x160];void* first;void* second;void* third;void* fourth;int index;unsigned capacity;};
// Inferred physical object field view; allocation528B observed, unaccessed derived fields not invented.
// 0x0000000140C74490
Object* sub_0000000140C74490(void*,void* a,void* b){auto p=static_cast<Object*>(reinterpret_cast<Allocator*>((char*)&g_0000000141998D18)->Alloc(0x210,4));if(p){new(p)Object;Object_1405FEA10(p,a,b);p->vptr=g_00000001416AC178;p->index=-1;p->first=nullptr;p->second=nullptr;p->third=nullptr;p->fourth=nullptr;p->capacity=8;return p;}return nullptr;}
