using U64=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original observed allocator-slot ABI view retaining canonical accessor declaration.
#include <new>
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,U64); // 0x000000014005CDA0
struct String_140035890{char*data;U64 size,capacity;char buffer[16];String_140035890(const String_140035890&source){sub_000000014005CDA0(this,source.data,source.size);}};

struct Entry_1400968E0
{
    Entry_1400968E0(const Entry_1400968E0& source);   // 0x0000000140097710
    char data[0x108];
};

struct Array_1400968E0
{
    Entry_1400968E0* data;                  // 0x00
    U64 size;                               // 0x08
    U64 capacity;                           // 0x10
};

struct Object_1400968E0
{
    Array_1400968E0 tEntries;               // 0x00
    String_140035890 tName;                 // 0x18
};

// Copy constructor: copies the entries one by one (0x140097710), then the name.
// 0x00000001400968E0
Object_1400968E0* sub_00000001400968E0(Object_1400968E0* self, const Object_1400968E0* source)
{
    self->tEntries.data = nullptr;
    self->tEntries.size = 0;
    self->tEntries.capacity = 0;
    const Entry_1400968E0* last = source->tEntries.data + source->tEntries.size;
    const Entry_1400968E0* first = source->tEntries.data;
    U64 count = last - first;
    auto allocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
    auto allocate = allocator->table->allocate;
    auto dest = static_cast<Entry_1400968E0*>(allocate(allocator, count * sizeof(Entry_1400968E0), 16));
    self->tEntries.data = dest;
    self->tEntries.capacity = count & 0x7fffffffffffffffull;
    U64 n = 0;
    for (; first != last; ++n, ++first)
        new (&dest[n]) Entry_1400968E0(*first);
    self->tEntries.size = count;
    new (&self->tName) String_140035890(source->tName);
    return self;
}
