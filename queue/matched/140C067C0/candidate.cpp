struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Object_140C06900
{
    Object_140C06900::~Object_140C06900(); // 0x0000000140C06900
};
struct Table_140C0A680;
void sub_0000000140C0A680(Table_140C0A680*); // 0x0000000140C0A680
struct Array_140C0A730;
void sub_0000000140C0A730(Array_140C0A730*); // 0x0000000140C0A730
extern char g_00000001418044C8[]; // 0x00000001418044C8
struct Service;
struct ServiceVtbl{void* slots[8];void(*Release)(Service*,unsigned);};struct Service{ServiceVtbl* vptr;};
struct Owner{void* vptr;unsigned id;unsigned pad;Service* service;};
// Inferred ClientLeaderboardService teardown; observed subobject extents only.
// 0x0000000140C067C0
void sub_0000000140C067C0(Owner* self){char* end=reinterpret_cast<char*>(self)+0x2F018;sub_0000000140C0A680(reinterpret_cast<Table_140C0A680*>(end));for(unsigned long long n=5;n;--n){end-=0x70D0;reinterpret_cast<Object_140C06900*>(end)->~Object_140C06900();}auto bytes=reinterpret_cast<char*>(self);bytes[0xBBE8]=0;if(*reinterpret_cast<long long*>(bytes+0xB590)>=0){auto data=*reinterpret_cast<void**>(bytes+0xB580);sub_0000000140BB4BD0()->Free(data);*reinterpret_cast<void**>(bytes+0xB580)=nullptr;}sub_0000000140C0A730(reinterpret_cast<Array_140C0A730*>(bytes+0x28));self->vptr=&g_00000001418044C8;self->service->vptr->Release(self->service,self->id);}





