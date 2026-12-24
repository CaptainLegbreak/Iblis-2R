void sub_00000001414E8158(void* p);   // 0x00000001414E8158
// iblis: differs CRT free; called here with the block to free in rcx

typedef unsigned int SizeType;

// rapidjson 1.1 CrtAllocator: Free is std::free.
struct CrtAllocator_1410BEAC0
{
    static const bool kNeedFree = true;
    static void Free(void* ptr) { sub_00000001414E8158(ptr); }
};

// rapidjson 1.1 GenericValue<UTF8<>, CrtAllocator> with 48-bit pointers
struct Value_1410BEAC0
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

    ~Value_1410BEAC0();

    const char* GetStringPointer() const { return (const char*)(data_.s.str & 0x0000FFFFFFFFFFFFull); }
    Value_1410BEAC0* GetElementsPointer() const { return (Value_1410BEAC0*)(data_.a.elements & 0x0000FFFFFFFFFFFFull); }
    Member* GetMembersPointer() const { return (Member*)(data_.o.members & 0x0000FFFFFFFFFFFFull); }
    Member* MemberBegin();
    Member* MemberEnd();
};

struct Value_1410BEAC0::Member
{
    Value_1410BEAC0 name;                   // 0x00
    Value_1410BEAC0 value;                  // 0x10
};

inline Value_1410BEAC0::Member* Value_1410BEAC0::MemberBegin() { return GetMembersPointer(); }
inline Value_1410BEAC0::Member* Value_1410BEAC0::MemberEnd() { return GetMembersPointer() + data_.o.size; }

// ~GenericValue(): frees what the value owns (array elements, object members, a copied string).
// 0x00000001410BEAC0
Value_1410BEAC0::~Value_1410BEAC0()
{
    if (CrtAllocator_1410BEAC0::kNeedFree)
    {
        switch (data_.f.flags)
        {
        case kArrayFlag:
        {
            Value_1410BEAC0* e = GetElementsPointer();
            for (Value_1410BEAC0* v = e; v != e + data_.a.size; ++v)
                v->~Value_1410BEAC0();
            CrtAllocator_1410BEAC0::Free(e);
        }
        break;

        case kObjectFlag:
            for (Member* m = MemberBegin(); m != MemberEnd(); ++m)
                m->~Member();
            CrtAllocator_1410BEAC0::Free(GetMembersPointer());
            break;

        case kCopyStringFlag:
            CrtAllocator_1410BEAC0::Free(const_cast<char*>(GetStringPointer()));
            break;

        default:
            break;
        }
    }
}
