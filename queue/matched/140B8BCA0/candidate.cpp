struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Object_140B8BDE0
{
    Object_140B8BDE0::~Object_140B8BDE0(); // 0x0000000140B8BDE0
};
struct Table_140B8F9B0;
void sub_0000000140B8F9B0(Table_140B8F9B0*); // 0x0000000140B8F9B0
struct Array_140B8FA60;
void sub_0000000140B8FA60(Array_140B8FA60*); // 0x0000000140B8FA60
extern char g_0000000141717598[]; // 0x0000000141717598
struct Service;
struct ServiceVtbl{void* slots[8];void(*Release)(Service*,unsigned);};struct Service{ServiceVtbl* vptr;};
struct Owner{void* vptr;unsigned id;unsigned pad;Service* service;};
// Inferred ClientLeaderboardService teardown; observed subobject extents only.
// 0x0000000140B8BCA0
void sub_0000000140B8BCA0(Owner* self){char* end=reinterpret_cast<char*>(self)+0x2F018;sub_0000000140B8F9B0(reinterpret_cast<Table_140B8F9B0*>(end));for(unsigned long long n=5;n;--n){end-=0x70D0;reinterpret_cast<Object_140B8BDE0*>(end)->~Object_140B8BDE0();}auto bytes=reinterpret_cast<char*>(self);bytes[0xBBE8]=0;if(*reinterpret_cast<long long*>(bytes+0xB590)>=0){auto data=*reinterpret_cast<void**>(bytes+0xB580);sub_0000000140B3AC60()->Free(data);*reinterpret_cast<void**>(bytes+0xB580)=nullptr;}sub_0000000140B8FA60(reinterpret_cast<Array_140B8FA60*>(bytes+0x28));self->vptr=&g_0000000141717598;self->service->vptr->Release(self->service,self->id);}





