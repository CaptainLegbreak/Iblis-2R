struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Inner_1405A26B0;
void sub_0000000140088E90(Inner_1405A26B0*,Inner_1405A26B0*); // 0x0000000140088E90
struct alignas(8) Payload_1402A5F00{char data[0xb8];
Payload_1402A5F00(const Payload_1402A5F00&); // 0x00000001402A5050
// iblis: differs actual B8 payload copy constructor, as independently declared in matched2A4FD0 and2A5F00; Win64 RCX destination/RDX source is the same physical void(void*,void*) entry.
~Payload_1402A5F00(){struct Header{void*data;unsigned long long size;long long cap;};auto h=reinterpret_cast<Header*>(data);if(h->cap>=0){auto memory=h->data;sub_0000000140BB4BD0()->Free(memory);}}Payload_1402A5F00&operator=(Payload_1402A5F00&other){sub_0000000140088E90(reinterpret_cast<Inner_1405A26B0*>(this),reinterpret_cast<Inner_1405A26B0*>(&other));return *this;}};
struct Record{int id;Payload_1402A5F00 payload;};struct Self{char gap[0x38];Record*data;};
// Non-original record view; actual B8 payload ctor extent confirmed in matched2A4FD0/2A5F00 and192B stride.
// 0x000000014082C7D0
void sub_000000014082C7D0(Self*self,unsigned long long a,unsigned long long b){auto first=self->data+a;auto second=self->data+b;Record temp(*first);first->id=second->id;first->payload=second->payload;second->id=temp.id;second->payload=temp.payload;}



