#include <intrin.h>
#include <atomic>
// Non-original explicit prefix views of the observed owner, manager and stack callback.
struct Callback_EE45E0{void* vtable;void* token;};
struct Manager_EE45E0{virtual void Destroy(int);virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Commit(Callback_EE45E0*);volatile long refs;};
extern Manager_EE45E0* g_0000000141E2AED8; // 0x0000000141E2AED8
extern char g_00000001417AE558; // 0x00000001417AE558
typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
struct Owner_EE45E0{char pad0[8];unsigned int f08;char pad0C[0x14];unsigned int f20;char pad24[0x14];unsigned long long f38;unsigned int f40;char pad44[4];unsigned int f48;char pad4C[12];unsigned int f58;char pad5C[4];unsigned char f60;char pad61[15];unsigned int f70;char pad74[12];unsigned long long token;volatile long state;};
// Finalizes once through a retained manager and optionally clears the owner's payload.
// 0x0000000140EE45E0
void sub_0000000140EE45E0(Owner_EE45E0* owner,bool clear){if(owner->state)return;Callback_EE45E0 callback{&g_00000001417AE558,&owner->token};Manager_EE45E0* manager=g_0000000141E2AED8;if(manager){
_InterlockedIncrement(&manager->refs);
}manager->Commit(&callback);if(_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(reinterpret_cast<unsigned long long>(manager)+8),-1)==1){manager->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(manager,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(manager,0);}_InterlockedExchange(&owner->state,1);if(clear){owner->f38=0;owner->f40=0;owner->f48=0;owner->f60=0;owner->f58=0;owner->f70=0;owner->f08=0;owner->f20=0;}}





