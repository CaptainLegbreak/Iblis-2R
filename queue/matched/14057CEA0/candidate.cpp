#include <intrin.h>
struct Ref{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile uses,weaks;};
struct Resource{virtual void Destroy(int);char gap[0x20];short volatile refs;};
struct Global_1407C14D0;
Global_1407C14D0* sub_00000001407C14D0(); // 0x00000001407C14D0
struct Alloc{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
void sub_00000001406435A0(void*); // 0x00000001406435A0
// iblis: differs called here on the member object through a plain pointer; the other units declare it as a member function
struct Owner{char gap[0xB0];void* buffer;void* obj;Ref* ref;Resource* resource;};
// 0x000000014057CEA0
void sub_000000014057CEA0(Owner*self){auto resource=self->resource;if(resource&&_InterlockedExchangeAdd16(&resource->refs,-1)==1){resource->Destroy(0);auto a=reinterpret_cast<Alloc*>((reinterpret_cast<char*>(sub_00000001407C14D0()))+0x1A8);a->Free(resource);}auto ref=self->ref;if(ref&&_InterlockedExchangeAdd(&ref->uses,-1)==1){ref->Destroy();auto nOld = _InterlockedExchangeAdd(&ref->weaks,-1);
if(nOld-1==0)ref->DeleteThis();}if(self->buffer)sub_00000001406435A0(self->buffer);}
