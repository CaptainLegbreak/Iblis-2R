#include "D2R/Allocator.h"
struct Interface{virtual void Destroy(unsigned);virtual void Slot1();virtual void Stop();};
extern Interface* g_0000000141DCCFC0; // 0x0000000141DCCFC0
extern void* g_0000000141D205E0; // 0x0000000141D205E0
struct Member_14006EFD0 {
~Member_14006EFD0(); // 0x0000000140077120
// iblis: differs actual one-this destructor entry is proven by matched079D20/5D0CC0; older 25-unit four-formal passthrough model has unused register positions never set here.
};
void sub_00000001410C53C0(); // 0x00000001410C53C0
void sub_00000001410A9430(); // 0x00000001410A9430
// Non-original shutdown view, actual reload/clear ownership phases aroundopaquevirtual/middlewarecalls.
// 0x0000000140BBB8B0
void sub_0000000140BBB8B0()
{if(g_0000000141DCCFC0){g_0000000141DCCFC0->Stop();auto object=g_0000000141DCCFC0;g_0000000141DCCFC0=nullptr;if(object)object->Destroy(1);}if(g_0000000141D205E0){sub_00000001410C53C0();auto object=g_0000000141D205E0;if(object){reinterpret_cast<Member_14006EFD0*>(object)->~Member_14006EFD0();GetAllocator()->Free(object);}g_0000000141D205E0=nullptr;}sub_00000001410A9430();}

