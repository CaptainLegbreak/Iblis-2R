struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Resource;
void Release(void*); // 0x00000001408AAD30
// iblis: differs this caller proves RCX resource argument by explicit nullable field120 load/test/call; same physical pointer entry already used in matched545A40, older void passthrough units discard argument.
struct Buffer{void*data;unsigned long long size;long long capacity;char storage[0x30];~Buffer(){if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);}}};
struct Owner{Buffer a,b,c,d;Resource*resource;};
// Non-original member names, observed four72B ownership buffers destroyed inreverseorder after resource release.
// 0x00000001404D5A00
void sub_00000001404D5A00(Owner*self){if(self->resource)Release(self->resource);self->d.~Buffer();self->c.~Buffer();self->b.~Buffer();self->a.~Buffer();}

