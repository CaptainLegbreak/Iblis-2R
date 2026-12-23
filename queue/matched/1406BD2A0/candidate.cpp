// non-original: volatile initialization state retains the observed final publication after pointer initialization.

#include <new>
struct Allocator_140682150{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0
extern const char g_0000000141745918[]; // 0x0000000141745918
struct Base_1406BD2A0{const void* pVtbl;char unknown8[0x558-8];Base_1406BD2A0(void* a,void* b){((void*)sub_00000001406732B0((Panel_1406732B0*)this, (const char*)a, b));}};
struct Object_1406BD2A0:Base_1406BD2A0{volatile unsigned long long n558;void* p560;void* p568;void* p570;void* p578;Object_1406BD2A0(void* a,void* b):Base_1406BD2A0(a,b){pVtbl=g_0000000141745918;p560=nullptr;p568=nullptr;p570=nullptr;p578=nullptr;n558=1;}};
// 0x00000001406BD2A0
Object_1406BD2A0* sub_00000001406BD2A0(void* pUnused,void* a,void* b){void* p=((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(0x580,4);return p?new(p)Object_1406BD2A0(a,b):nullptr;}
