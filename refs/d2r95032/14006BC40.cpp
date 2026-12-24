// rapidjson 1.1 GenericValue<UTF8<>, MemoryPoolAllocator<>> deep copy constructor
// GenericValue(const GenericValue& rhs, Allocator& allocator, bool copyConstStrings): objects and arrays are copied
// member by member into the pool, strings are copied unless they are constant, everything else is copied as is.
struct Arena_14006B3A0;
void* sub_000000014006B3A0(Arena_14006B3A0* pArena, size_t nSize);   // 0x000000014006B3A0

typedef unsigned int SizeType;

// rapidjson 1.1 GenericStringRef<char>
struct StringRef_14006BEB0
{
    const char* s;                          // 0x00
    SizeType length;                        // 0x08

    StringRef_14006BEB0(const char* str, SizeType len) : s(str ? str : emptyString), length(len) {}

    static const char emptyString[];
};
const char StringRef_14006BEB0::emptyString[] = { '\0' };   // 0x0000000141717B68

struct Member_14006BC40;

// rapidjson 1.1 GenericValue<UTF8<>, MemoryPoolAllocator<>> data, 48-bit pointers
struct Value_14006BEB0
{
    enum
    {
        kObjectType = 3,
        kArrayType = 4,
        kStringType = 5,
        kTypeMask = 0x07,
        kConstStringFlag = 0x0405,
        kInlineStrFlag = 0x1000,
        kObjectFlag = 3,
        kArrayFlag = 4,
        kMaxShortSize = 13,
    };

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
            char str[kMaxShortSize + 1];    // 0x00; str[13] holds MaxSize - length
        } ss;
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

    Value_14006BEB0(const Value_14006BEB0& rhs, void* allocator, bool copyConstStrings = false);

    int GetType() const { return data_.f.flags & kTypeMask; }
    const char* GetString() const { return (data_.f.flags & kInlineStrFlag) ? data_.ss.str : (const char*)(data_.s.str & 0x0000FFFFFFFFFFFFull); }
    SizeType GetStringLength() const { return (data_.f.flags & kInlineStrFlag) ? (SizeType)(kMaxShortSize - data_.ss.str[kMaxShortSize]) : data_.s.length; }
    const Member_14006BC40* GetMembersPointer() const { return (const Member_14006BC40*)(data_.o.members & 0x0000FFFFFFFFFFFFull); }
    const Value_14006BEB0* GetElementsPointer() const { return (const Value_14006BEB0*)(data_.a.elements & 0x0000FFFFFFFFFFFFull); }
    void SetMembersPointer(Member_14006BC40* p) { data_.o.members = (data_.o.members & 0xFFFF000000000000ull) | (unsigned long long)p; }
    void SetElementsPointer(Value_14006BEB0* p) { data_.a.elements = (data_.a.elements & 0xFFFF000000000000ull) | (unsigned long long)p; }

    void SetStringRaw(const StringRef_14006BEB0& s, void* allocator);   // 0x000000014006BEB0
};
struct Member_14006BC40
{
    Value_14006BEB0 name;                   // 0x00
    Value_14006BEB0 value;                  // 0x10
};

inline void* operator new(size_t, void* p) noexcept { return p; }

// 0x000000014006BC40
Value_14006BEB0::Value_14006BEB0(const Value_14006BEB0& rhs, void* allocator, bool copyConstStrings)
{
    switch (rhs.GetType())
    {
    case kObjectType:
    {
        SizeType count = rhs.data_.o.size;
        Member_14006BC40* lm = (Member_14006BC40*)sub_000000014006B3A0((Arena_14006B3A0*)allocator, count * sizeof(Member_14006BC40));
        const Member_14006BC40* rm = rhs.GetMembersPointer();
        for (SizeType i = 0; i < count; i++)
        {
            new (&lm[i].name) Value_14006BEB0(rm[i].name, allocator);
            new (&lm[i].value) Value_14006BEB0(rm[i].value, allocator);
        }
        data_.f.flags = kObjectFlag;
        data_.o.size = data_.o.capacity = count;
        SetMembersPointer(lm);
    }
    break;
    case kArrayType:
    {
        SizeType count = rhs.data_.a.size;
        Value_14006BEB0* le = (Value_14006BEB0*)sub_000000014006B3A0((Arena_14006B3A0*)allocator, count * sizeof(Value_14006BEB0));
        const Value_14006BEB0* re = rhs.GetElementsPointer();
        for (SizeType i = 0; i < count; i++)
            new (&le[i]) Value_14006BEB0(re[i], allocator);
        data_.f.flags = kArrayFlag;
        data_.a.size = data_.a.capacity = count;
        SetElementsPointer(le);
    }
    break;
    case kStringType:
        if (rhs.data_.f.flags == kConstStringFlag)
        {
            data_.f.flags = rhs.data_.f.flags;
            data_ = rhs.data_;
        }
        else
            SetStringRaw(StringRef_14006BEB0(rhs.GetString(), rhs.GetStringLength()), allocator);
        break;
    default:
        data_.f.flags = rhs.data_.f.flags;
        data_ = rhs.data_;
        break;
    }
}
