struct IAllocator_415AEB00 { virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_000000014091C340(void*); // 0x000000014091C340
// iblis: differs native RCX item pointer is consumed by this observed cleanup, as in verified range destructor1405B71B0.
struct Entry_1405B71B0 { char data[0x118]; };
void sub_00000001405B71B0(Entry_1405B71B0*,Entry_1405B71B0*); // 0x00000001405B71B0
struct Buffer_1405A2AF0 { void* data; long long size,capacity; ~Buffer_1405A2AF0(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}} };
// non-original: inferred aggregate ownership view, offsets established by cleanup order.
struct Object_1405A2AF0 { Entry_1405B71B0* data; long long count,capacity; Buffer_1405A2AF0 first; char unknown[0xD0-0x30]; Buffer_1405A2AF0 second; char tail[0x118-0xE8]; void* owned; };
// 0x00000001405A2AF0
void sub_00000001405A2AF0(Object_1405A2AF0* self) {
 if(self->owned)sub_000000014091C340(self->owned);
 self->second.~Buffer_1405A2AF0(); self->first.~Buffer_1405A2AF0();
 sub_00000001405B71B0(self->data,self->data+self->count);
 if(self->capacity>=0){ auto memory=self->data;sub_0000000140BB4BD0()->Free(memory);self->data=nullptr; }
}

