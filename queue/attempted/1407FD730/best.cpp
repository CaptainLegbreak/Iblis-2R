#include <intrin.h>
struct Item_1407FC010{virtual void Destroy(int);volatile long uses;};
struct List_1407FC010{unsigned count,pad;Item_1407FC010**data;unsigned n10,n14;};
void sub_00000001407FC070(Item_1407FC010*); // 0x00000001407FC070
void sub_00000001407E3030(void**); // 0x00000001407E3030
using FreeHook=void(*)(void*,int);
extern FreeHook g_0000000141DE7278; // 0x0000000141DE7278
// Non-original names; actual verified61D0E0 assignment semantics specialized by ordinary null argument.
inline void Assign(Item_1407FC010**slot,Item_1407FC010*value){auto old=*slot;if(value==old)return;if(value){_InterlockedIncrement(&value->uses);old=*slot;}*slot=value;if(old&&_InterlockedExchangeAdd(&old->uses,-1)==1){old->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(old,0);else reinterpret_cast<FreeHook>(sub_00000001407E3030)(old,0);}}
// 0x00000001407FD730
void sub_00000001407FD730(List_1407FC010*self){self->n14=0;self->n10=self->count;for(unsigned i=0;i<self->count;++i){if(self->data[i])sub_00000001407FC070(self->data[i]);Assign(&self->data[i],nullptr);}}
