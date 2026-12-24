struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct String_14007A040;
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct alignas(8) String_14025D300{char data[0xb8];
String_14025D300(const String_14025D300&); // 0x000000014025D300
// iblis: differs actual B8 payload copy constructor, as independently declared in matched2A4FD0 and2A5F00; Win64 RCX destination/RDX source is the same physical void(void*,void*) entry.
~String_14025D300(){struct Header{void*data;unsigned long long size;long long cap;};auto h=reinterpret_cast<Header*>(data);if(h->cap>=0){auto memory=h->data;sub_0000000140B3AC60()->Free(memory);}}String_14025D300&operator=(String_14025D300&other){(reinterpret_cast<String_14007A040*>(this))->MoveFrom(*(String_14007A040*)(reinterpret_cast<String_14007A040*>(&other)));return *this;}};
struct Record{int id;String_14025D300 payload;};struct Self{char gap[0x38];Record*data;};
// Non-original record view; actual B8 payload ctor extent confirmed in matched2A4FD0/2A5F00 and192B stride.
// 0x00000001407BB690
void sub_00000001407BB690(Self*self,unsigned long long a,unsigned long long b){auto first=self->data+a;auto second=self->data+b;Record temp(*first);first->id=second->id;first->payload=second->payload;second->id=temp.id;second->payload=temp.payload;}



