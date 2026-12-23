#include <new>
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417998A8[]; // 0x00000001417998A8
struct Allocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
void* Object_14066E350(void*,void*,void*); // 0x000000014066E350
struct Object{const void* vptr;char base8[0x160];void* first;void* second;void* third;void* fourth;int index;unsigned capacity;};
// Inferred physical object field view; allocation528B observed, unaccessed derived fields not invented.
// 0x0000000140CF7230
Object* sub_0000000140CF7230(void*,void* a,void* b){auto p=static_cast<Object*>(reinterpret_cast<Allocator*>((char*)&g_0000000141A87F18)->Alloc(0x210,4));if(p){new(p)Object;Object_14066E350(p,a,b);p->vptr=g_00000001417998A8;p->index=-1;p->first=nullptr;p->second=nullptr;p->third=nullptr;p->fourth=nullptr;p->capacity=8;return p;}return nullptr;}
