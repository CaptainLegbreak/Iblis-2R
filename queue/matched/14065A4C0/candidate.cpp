#include <new>
#include <cstring>
struct Allocator_1406127A0{virtual void Slot0();virtual void* Allocate(unsigned __int64,unsigned __int64);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_000000014165A220[]; // 0x000000014165A220
void* Object_1405FEA10(void*,void*,void*); // 0x00000001405FEA10
struct Base_1406127A0{const void* pVtbl;char unk8[0x160];Base_1406127A0(void* a,void* b){Object_1405FEA10(this,a,b);}};
struct Object_14065A4C0:Base_1406127A0{unsigned __int64 initial[2];void* p178;void* p180;void* p188;unsigned int n190;void* p198;Object_14065A4C0(void* a,void* b):Base_1406127A0(a,b){pVtbl=g_000000014165A220;memset(initial,0,sizeof initial);p178=nullptr;p180=nullptr;p188=nullptr;n190=0;p198=nullptr;}};
// Inferred derived widget allocation; verified682150 base constructor/layout reused, ordinary member zeroing.
// 0x000000014065A4C0
Object_14065A4C0* sub_000000014065A4C0(void*,void* first,void* second){void* memory=((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(sizeof(Object_14065A4C0),4);return memory?new(memory)Object_14065A4C0(first,second):nullptr;}
