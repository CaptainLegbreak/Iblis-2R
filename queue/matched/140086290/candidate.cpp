using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original observed allocator-slot ABI view retaining canonical accessor declaration.
#include <new>
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0*,const char*,U64); // 0x000000014005CDB0
struct String_1400357E0{char*data;U64 size,capacity;char buffer[16];String_1400357E0(const String_1400357E0&source){sub_000000014005CDB0(this,source.data,source.size);}};

struct Entry_140086290
{
    Entry_140086290(const Entry_140086290& source);   // 0x00000001400870C0
    char data[0x108];
};

struct Array_140086290
{
    Entry_140086290* data;                  // 0x00
    U64 size;                               // 0x08
    U64 capacity;                           // 0x10
};

struct Object_140086290
{
    Array_140086290 tEntries;               // 0x00
    String_1400357E0 tName;                 // 0x18
};

// Copy constructor: copies the entries one by one (0x1400870C0), then the name.
// 0x0000000140086290
Object_140086290* sub_0000000140086290(Object_140086290* self, const Object_140086290* source)
{
    self->tEntries.data = nullptr;
    self->tEntries.size = 0;
    self->tEntries.capacity = 0;
    const Entry_140086290* last = source->tEntries.data + source->tEntries.size;
    const Entry_140086290* first = source->tEntries.data;
    U64 count = last - first;
    auto allocator = reinterpret_cast<Allocator*>(sub_0000000140B3AC60());
    auto allocate = allocator->table->allocate;
    auto dest = static_cast<Entry_140086290*>(allocate(allocator, count * sizeof(Entry_140086290), 16));
    self->tEntries.data = dest;
    self->tEntries.capacity = count & 0x7fffffffffffffffull;
    U64 n = 0;
    for (; first != last; ++n, ++first)
        new (&dest[n]) Entry_140086290(*first);
    self->tEntries.size = count;
    new (&self->tName) String_1400357E0(source->tName);
    return self;
}
