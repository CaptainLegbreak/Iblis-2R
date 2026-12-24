#include <new>
struct Allocator_1406127A0{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141653388[]; // 0x0000000141653388
void* Object_1405FEA10(void*,void*,void*); // 0x00000001405FEA10
struct Base_1406127A0{const void* pVtbl;char unk8[0x160];Base_1406127A0(void* pFirst,void* pSecond){Object_1405FEA10(this,pFirst,pSecond);}};
struct Object_1406127A0:Base_1406127A0{int nType;unsigned long long n170,n178,n180,n188;Object_1406127A0(void* pFirst,void* pSecond):Base_1406127A0(pFirst,pSecond){nType=125;pVtbl=g_0000000141653388;n170=0;n178=0;n180=0;n188=0;}};
// 0x00000001406127A0
Object_1406127A0* sub_00000001406127A0(void* pUnused,void* pFirst,void* pSecond){void* pMemory=((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(400,4);return pMemory?new(pMemory)Object_1406127A0(pFirst,pSecond):nullptr;}

