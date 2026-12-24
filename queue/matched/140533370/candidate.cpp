
#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct RefCount_14089E520{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct String_140533370{void* pData;unsigned long long nSize;long long nCapacity;char inlineBuffer[16];~String_140533370(){if(nCapacity>=0){void* p=pData;sub_0000000140B3AC60()->Free(p);}}};
struct Shared_140533370{void* pObject;RefCount_14089E520* pControl;~Shared_140533370(){auto p=pControl;if(p&&_InterlockedExchangeAdd(&p->nUses,-1)==1){p->Destroy();long n=_InterlockedExchangeAdd(&p->nWeaks,-1);if(n-1==0)p->DeleteThis();}}};
struct Object_140533370{char unk0[0x18];String_140533370 first;char unk40[0xD8-0x40];Shared_140533370 ref;String_140533370 last;~Object_140533370();};
// 0x0000000140533370
Object_140533370::~Object_140533370(){}
