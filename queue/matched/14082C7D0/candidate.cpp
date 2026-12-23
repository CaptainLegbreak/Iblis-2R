struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct String_140088E90;
struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct alignas(8) String_1402A5050{char data[0xb8];
String_1402A5050(const String_1402A5050&); // 0x00000001402A5050
// iblis: differs actual B8 payload copy constructor, as independently declared in matched2A4FD0 and2A5F00; Win64 RCX destination/RDX source is the same physical void(void*,void*) entry.
~String_1402A5050(){struct Header{void*data;unsigned long long size;long long cap;};auto h=reinterpret_cast<Header*>(data);if(h->cap>=0){auto memory=h->data;sub_0000000140BB4BD0()->Free(memory);}}String_1402A5050&operator=(String_1402A5050&other){(reinterpret_cast<String_140088E90*>(this))->MoveFrom(*(String_140088E90*)(reinterpret_cast<String_140088E90*>(&other)));return *this;}};
struct Record{int id;String_1402A5050 payload;};struct Self{char gap[0x38];Record*data;};
// Non-original record view; actual B8 payload ctor extent confirmed in matched2A4FD0/2A5F00 and192B stride.
// 0x000000014082C7D0
void sub_000000014082C7D0(Self*self,unsigned long long a,unsigned long long b){auto first=self->data+a;auto second=self->data+b;Record temp(*first);first->id=second->id;first->payload=second->payload;second->id=temp.id;second->payload=temp.payload;}



