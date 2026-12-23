#include <new>
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179A048[]; // 0x000000014179A048
struct Allocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);};
void* sub_0000000140CC29B0(void*,void*,void*); // 0x0000000140CC29B0
struct Object{const void* vptr;char base8[0x1E0];float first,second,third,fourth;unsigned count;};
// 0x0000000140CFE4B0
Object* sub_0000000140CFE4B0(void*,void* a,void* b){auto p=static_cast<Object*>(reinterpret_cast<Allocator*>((char*)&g_0000000141A87F18)->Alloc(0x200,4));if(p){new(p)Object;sub_0000000140CC29B0(p,a,b);p->vptr=g_000000014179A048;p->first=1.f;p->second=.5f;p->third=1.f;p->fourth=.025f;p->count=100;return p;}return nullptr;}
