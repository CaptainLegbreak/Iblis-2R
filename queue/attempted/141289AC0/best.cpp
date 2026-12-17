#include <intrin.h>
#include <new>
struct IAllocator{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
extern const char g_00000001417EDB58[]; // 0x00000001417EDB58
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58; // 0x0000000141DEAF58
void sub_0000000140713320(); // 0x0000000140713320
struct Message{const void* vptr;void* metadata;unsigned long long first,second,third,fourth;unsigned flags;unsigned pad;ProtoString_1413B9650* strings[3];bool active;Message(){vptr=g_00000001417EDB58;metadata=nullptr;third=0;fourth=0;flags=0;sub_0000000140713320();auto empty=g_0000000141DEAF58;first=0;strings[0]=empty;strings[1]=empty;strings[2]=empty;/* non-original: preserves observed string publication before return/remaining zero fields. */ _ReadWriteBarrier();second=0;active=false;}};
// 0x0000000141289AC0
Message* sub_0000000141289AC0(){auto p=static_cast<Message*>(GetAllocator()->Alloc(88,16));return p?new(p)Message:nullptr;}



