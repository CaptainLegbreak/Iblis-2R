#include <intrin.h>
struct _RTL_SRWLOCK{void*Ptr;};struct _RTL_CONDITION_VARIABLE{void*Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(_RTL_CONDITION_VARIABLE*,_RTL_SRWLOCK*,unsigned long,unsigned long);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(_RTL_CONDITION_VARIABLE*);

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis,int nId,void* pPayload);   // 0x00000001409A3300
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_98D5A0{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Node_98D5A0{Node_98D5A0*next;unsigned long long key;};
struct Owner_98D5A0{void*payload;unsigned long long key;long refs;};
extern _RTL_SRWLOCK g_0000000141D616E0; // 0x0000000141D616E0
extern _RTL_CONDITION_VARIABLE g_0000000141D616E8; // 0x0000000141D616E8
extern _RTL_CONDITION_VARIABLE g_0000000141D616F0; // 0x0000000141D616F0
extern int g_0000000141D616F8; // 0x0000000141D616F8
extern unsigned long long g_0000000141C240F0; // 0x0000000141C240F0
extern Node_98D5A0**g_0000000141C240F8; // 0x0000000141C240F8
extern unsigned long long g_0000000141C24100; // 0x0000000141C24100
// Non-original unsigned access to the signed canonical state uses the corresponding unsigned type, retaining the actual high-bit flag representation.
inline unsigned int&State_98D5A0(){return *reinterpret_cast<unsigned int*>(&g_0000000141D616F8);}
inline unsigned long long Hash_98D5A0(unsigned long long x){x^=x>>33;x*=0xff51afd7ed558ccdULL;x^=x>>33;x*=0xc4ceb9fe1a85ec53ULL;x^=x>>33;return x;}
inline Node_98D5A0**Find_98D5A0(unsigned long long key){auto link=&g_0000000141C240F8[(g_0000000141C240F0-1)&Hash_98D5A0(key)];for(auto node=*link;node&&key!=node->key;node=node->next)link=&node->next;return link;}
// Non-original inferred exclusive registry-release operation. CV argument pattern proves SleepConditionVariableSRW and WakeAllConditionVariable; no calls are executed by matching.
// 0x000000014091A9E0
void sub_000000014091A9E0(Owner_98D5A0*owner){AcquireSRWLockExclusive(&g_0000000141D616E0);while((int)State_98D5A0()<0)SleepConditionVariableSRW(&g_0000000141D616E8,&g_0000000141D616E0,~0UL,0);State_98D5A0()|=0x80000000u;while(State_98D5A0()&0x7fffffffu)SleepConditionVariableSRW(&g_0000000141D616F0,&g_0000000141D616E0,~0UL,0);ReleaseSRWLockExclusive(&g_0000000141D616E0);
if(_InterlockedExchangeAdd(&owner->refs,-1)==1){sub_00000001409A3300(&g_0000000141C1D818, 21, owner->payload);if(g_0000000141C240F8){auto link=Find_98D5A0(owner->key);auto node=*link;if(node){auto next=node->next;((Allocator_98D5A0*)sub_0000000140B3AC60())->Free(node);*link=next;--g_0000000141C24100;}}}
AcquireSRWLockExclusive(&g_0000000141D616E0);State_98D5A0()=0;WakeAllConditionVariable(&g_0000000141D616E8);ReleaseSRWLockExclusive(&g_0000000141D616E0);}



