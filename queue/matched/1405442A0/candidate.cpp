struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Resource;
void sub_000000014091C340(void*); // 0x000000014091C340
// iblis: differs this caller proves RCX resource argument by explicit nullable field120 load/test/call; same physical pointer entry already used in matched545A40, older void passthrough units discard argument.
struct Buffer{void*data;unsigned long long size;long long capacity;char storage[0x30];~Buffer(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}}};
struct Owner{Buffer a,b,c,d;Resource*resource;};
// Non-original member names, observed four72B ownership buffers destroyed inreverseorder after resource release.
// 0x00000001405442A0
void sub_00000001405442A0(Owner*self){if(self->resource)sub_000000014091C340(self->resource);self->d.~Buffer();self->c.~Buffer();self->b.~Buffer();self->a.~Buffer();}

