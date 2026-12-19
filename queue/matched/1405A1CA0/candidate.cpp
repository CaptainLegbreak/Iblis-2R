
#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct RefCount_14090FB40{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct String_1405A1CA0{void* pData;unsigned long long nSize;long long nCapacity;char inlineBuffer[16];~String_1405A1CA0(){if(nCapacity>=0){void* p=pData;sub_0000000140BB4BD0()->Free(p);}}};
struct Shared_1405A1CA0{void* pObject;RefCount_14090FB40* pControl;~Shared_1405A1CA0(){auto p=pControl;if(p&&_InterlockedExchangeAdd(&p->nUses,-1)==1){p->Destroy();long n=_InterlockedExchangeAdd(&p->nWeaks,-1);if(n-1==0)p->DeleteThis();}}};
struct Object_1405A1CA0{char unk0[0x18];String_1405A1CA0 first;char unk40[0xD8-0x40];Shared_1405A1CA0 ref;String_1405A1CA0 last;~Object_1405A1CA0();};
// 0x00000001405A1CA0
Object_1405A1CA0::~Object_1405A1CA0(){}
