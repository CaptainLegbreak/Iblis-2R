void sub_000000014157AA04(void* p);   // 0x000000014157AA04
// iblis: differs CRT free; called here with the block to free in rcx

typedef unsigned int SizeType;

// rapidjson 1.1 CrtAllocator: Free is std::free.
struct CrtAllocator_141143100
{
    static const bool kNeedFree = true;
    static void Free(void* ptr) { sub_000000014157AA04(ptr); }
};

// rapidjson 1.1 GenericValue<UTF8<>, CrtAllocator> with 48-bit pointers
struct Value_141143100
{
    enum
    {
        kObjectFlag = 3,
        kArrayFlag = 4,
        kCopyStringFlag = 0x0C05,
    };

    struct Member;

    union
    {
        struct
        {
            SizeType length;                // 0x00
            SizeType hashcode;              // 0x04
            unsigned long long str;         // 0x08 (low 48 bits)
        } s;
        struct
        {
            SizeType size;                  // 0x00
            SizeType capacity;              // 0x04
            unsigned long long members;     // 0x08 (low 48 bits)
        } o;
        struct
        {
            SizeType size;                  // 0x00
            SizeType capacity;              // 0x04
            unsigned long long elements;    // 0x08 (low 48 bits)
        } a;
        struct
        {
            char payload[0x0E];
            unsigned short flags;           // 0x0E
        } f;
    } data_;

    ~Value_141143100();

    const char* GetStringPointer() const { return (const char*)(data_.s.str & 0x0000FFFFFFFFFFFFull); }
    Value_141143100* GetElementsPointer() const { return (Value_141143100*)(data_.a.elements & 0x0000FFFFFFFFFFFFull); }
    Member* GetMembersPointer() const { return (Member*)(data_.o.members & 0x0000FFFFFFFFFFFFull); }
    Member* MemberBegin();
    Member* MemberEnd();
};

struct Value_141143100::Member
{
    Value_141143100 name;                   // 0x00
    Value_141143100 value;                  // 0x10
};

inline Value_141143100::Member* Value_141143100::MemberBegin() { return GetMembersPointer(); }
inline Value_141143100::Member* Value_141143100::MemberEnd() { return GetMembersPointer() + data_.o.size; }

// ~GenericValue(): frees what the value owns (array elements, object members, a copied string).
// 0x0000000141143100
Value_141143100::~Value_141143100()
{
    if (CrtAllocator_141143100::kNeedFree)
    {
        switch (data_.f.flags)
        {
        case kArrayFlag:
        {
            Value_141143100* e = GetElementsPointer();
            for (Value_141143100* v = e; v != e + data_.a.size; ++v)
                v->~Value_141143100();
            CrtAllocator_141143100::Free(e);
        }
        break;

        case kObjectFlag:
            for (Member* m = MemberBegin(); m != MemberEnd(); ++m)
                m->~Member();
            CrtAllocator_141143100::Free(GetMembersPointer());
            break;

        case kCopyStringFlag:
            CrtAllocator_141143100::Free(const_cast<char*>(GetStringPointer()));
            break;

        default:
            break;
        }
    }
}
