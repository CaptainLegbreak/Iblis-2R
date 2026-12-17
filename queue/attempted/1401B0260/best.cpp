#include <intrin.h>
#include <atomic>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
// Non-original prefix views of three embedded strings and the strong/weak control block.
struct Control_1B0260{virtual void Slot0();virtual void Slot1();virtual void Dispose();virtual void Delete();volatile long strong,weak;__forceinline long ReleaseWeak(){return _InterlockedExchangeAdd(&weak,-1)-1;}};
struct String_1B0260{void* data;unsigned long long length;long long capacity;};
struct Owner_1B0260{void* p0;Control_1B0260* control;char p10[0x18];String_1B0260 a;char p40[0x30];String_1B0260 b;char p88[0x30];String_1B0260 c;};
inline void Free_1B0260(String_1B0260& s){if(s.capacity>=0){void* data=s.data;sub_0000000140BB4BD0()->Free(data);}}
// Releases embedded strings in reverse order, then the shared control block.
// 0x00000001401B0260
void sub_00000001401B0260(Owner_1B0260* owner){Free_1B0260(owner->c);Free_1B0260(owner->b);Free_1B0260(owner->a);Control_1B0260* p=owner->control;if(p&&_InterlockedExchangeAdd(&p->strong,-1)==1){p->Dispose();if(p->ReleaseWeak()==0)p->Delete();}}




