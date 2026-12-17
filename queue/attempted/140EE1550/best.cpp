#include <intrin.h>
#include <atomic>
// Non-original explicit prefix views of the observed owner, manager and stack callback.
struct Callback_EE1550{void* vtable;void* token;};
struct Manager_EE1550{virtual void Destroy(int);virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Commit(Callback_EE1550*);volatile long refs;};
extern Manager_EE1550* g_0000000141E2AED8; // 0x0000000141E2AED8
extern char g_00000001417AE558; // 0x00000001417AE558
typedef void (*Free_0000000140614050)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
struct Owner_EE1550{char prefix[0xa0];unsigned long long token;volatile long state;};
struct Object_140EDFD30;
void sub_0000000140EDFD30(Object_140EDFD30*); // 0x0000000140EDFD30
// Finalizes once through a retained manager and optionally clears the owner's payload.
// 0x0000000140EE1550
void sub_0000000140EE1550(Owner_EE1550* owner,bool clear){if(owner->state)return;Callback_EE1550 callback{&g_00000001417AE558,&owner->token};Manager_EE1550* manager=g_0000000141E2AED8;if(manager){
_InterlockedIncrement(&manager->refs);
}manager->Commit(&callback);if(_InterlockedExchangeAdd(&manager->refs,-1)==1){manager->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(manager,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(manager,0);}_InterlockedExchange(&owner->state,1);if(clear)sub_0000000140EDFD30((Object_140EDFD30*)owner);}
