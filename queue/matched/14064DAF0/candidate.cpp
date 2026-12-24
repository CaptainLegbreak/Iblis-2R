// non-original: volatile initialization state retains the observed final publication after pointer initialization.

#include <new>
struct Allocator_1406127A0{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00
extern const char g_0000000141658D78[]; // 0x0000000141658D78
struct Base_14064DAF0{const void* pVtbl;char unknown8[0x558-8];Base_14064DAF0(void* a,void* b){((void*)sub_0000000140603A00((Panel_140603A00*)this, (const char*)a, b));}};
struct Object_14064DAF0:Base_14064DAF0{volatile unsigned long long n558;void* p560;void* p568;void* p570;void* p578;Object_14064DAF0(void* a,void* b):Base_14064DAF0(a,b){pVtbl=g_0000000141658D78;p560=nullptr;p568=nullptr;p570=nullptr;p578=nullptr;n558=1;}};
// 0x000000014064DAF0
Object_14064DAF0* sub_000000014064DAF0(void* pUnused,void* a,void* b){void* p=((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(0x580,4);return p?new(p)Object_14064DAF0(a,b):nullptr;}
