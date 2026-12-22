// rapidjson GenericValue::AddMember(GenericValue& name, GenericValue& value, Allocator&): grows the member array
// through MemberReserve (16, then by half) and moves the name and value in (RawAssign nulls the sources).
typedef unsigned int SizeType;

struct Arena_14006B2D0;
void* sub_000000014006B2D0(Arena_14006B2D0* pArena, void* pOld, unsigned long long nOldSize, unsigned long long nNewSize);   // 0x000000014006B2D0

struct Value_14006A040;
struct Member_14006A040;

// rapidjson GenericValue<UTF8<>, MemoryPoolAllocator<>>, 48-bit pointers
struct Value_14006A040
{
    enum { kDefaultObjectCapacity = 16 };
    union
    {
        struct
        {
            SizeType size;                  // 0x00
            SizeType capacity;              // 0x04
            unsigned long long members;     // 0x08 (low 48 bits)
        } o;
        struct
        {
            char payload[0x0E];
            unsigned short flags;           // 0x0E
        } f;
        struct
        {
            unsigned long long a, b;
        } raw;
    } data_;

    Member_14006A040* GetMembersPointer() const
    {
        return reinterpret_cast<Member_14006A040*>(data_.o.members & 0x0000FFFFFFFFFFFFull);
    }
    void SetMembersPointer(Member_14006A040* members)
    {
        data_.o.members = (data_.o.members & 0xFFFF000000000000ull) | reinterpret_cast<unsigned long long>(members);
    }
    void RawAssign(Value_14006A040& rhs)
    {
        data_ = rhs.data_;
        rhs.data_.f.flags = 0;
    }
    Value_14006A040& MemberReserve(SizeType newCapacity, Arena_14006B2D0& allocator);
    Value_14006A040& AddMember(Value_14006A040& name, Value_14006A040& value, Arena_14006B2D0& allocator);
};

struct Member_14006A040
{
    Value_14006A040 name;
    Value_14006A040 value;
};

inline Value_14006A040& Value_14006A040::MemberReserve(SizeType newCapacity, Arena_14006B2D0& allocator)
{
    if (newCapacity > data_.o.capacity)
    {
        SetMembersPointer(reinterpret_cast<Member_14006A040*>(sub_000000014006B2D0(&allocator, GetMembersPointer(),
            data_.o.capacity * sizeof(Member_14006A040), newCapacity * sizeof(Member_14006A040))));
        data_.o.capacity = newCapacity;
    }
    return *this;
}

// 0x000000014006A040
Value_14006A040& Value_14006A040::AddMember(Value_14006A040& name, Value_14006A040& value, Arena_14006B2D0& allocator)
{
    auto& o = data_.o;
    if (o.size >= o.capacity)
        MemberReserve(o.capacity == 0 ? kDefaultObjectCapacity : (o.capacity + (o.capacity + 1) / 2), allocator);
    Member_14006A040* members = GetMembersPointer();
    members[o.size].name.RawAssign(name);
    members[o.size].value.RawAssign(value);
    o.size++;
    return *this;
}
