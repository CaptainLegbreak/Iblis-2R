#include <cstdint>
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x140BB4BD0
// non-original: observed initialized link-prefix model and low32 address displacement, not a complete Storm container declaration.
struct Link{Link* next;uintptr_t previous;void Unlink(){if(next){Link* p;if(!(previous&1)&&previous){int displacement=(unsigned)(uintptr_t)this-(unsigned)next->previous;p=reinterpret_cast<Link*>(previous+(intptr_t)displacement);}else p=reinterpret_cast<Link*>(previous&~uintptr_t(1));p->next=next;next->previous=previous;next=nullptr;previous=0;}}};
struct Object{void* prefix;Link first,second;void* data;};
// 0x140238140
void sub_0000000140238140(Object* self){sub_0000000140BB4BD0()->Free(self->data);self->second.Unlink();self->first.Unlink();}
