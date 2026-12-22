// rapidjson GenericValue::FindMember(const Ch*): wraps the name in a string value and walks the object's members.
#include <cstring>
typedef unsigned int SizeType;
typedef unsigned long long uintptr_t;

template <typename Ch>
inline SizeType StrLen(const Ch* s)
{
    return SizeType(strlen(s));

}

// rapidjson 1.1 GenericValue<UTF8<>, CrtAllocator> with 48-bit pointers
struct Value_141143100
{
    enum
    {
        kConstStringFlag = 0x0405,
        kInlineStrFlag = 0x1000,
    };
    enum { MaxChars = 14, MaxSize = MaxChars - 1, LenPos = MaxSize };

    struct Member;

    struct ShortString
    {
        char str[MaxChars];
        SizeType GetLength() const { return (SizeType)(MaxSize - str[LenPos]); }
    };
    union Data
    {
        struct
        {
            SizeType length;                // 0x00
            SizeType hashcode;              // 0x04
            const char* str;                // 0x08 (low 48 bits)
        } s;
        ShortString ss;
        struct
        {
            SizeType size;                  // 0x00
            SizeType capacity;              // 0x04
            Member* members;                // 0x08 (low 48 bits)
        } o;
        struct
        {
            char payload[0x0E];
            unsigned short flags;           // 0x0E
        } f;
    };
    Data data_;

    ~Value_141143100();   // 0x0000000141143100
    explicit Value_141143100(const char* s) : data_() { SetStringRaw(s); }
    void SetStringRaw(const char* s)
    {
        data_.f.flags = kConstStringFlag;
        SetStringPointer(s);
        data_.s.length = StrLen(s);
    }
    const char* GetStringPointer() const { return (const char*)((uintptr_t)data_.s.str & 0x0000FFFFFFFFFFFFull); }
    const char* SetStringPointer(const char* str) { return data_.s.str = (const char*)(((uintptr_t)data_.s.str & 0xFFFF000000000000ull) | (uintptr_t)str); }
    Member* GetMembersPointer() const { return (Member*)((uintptr_t)data_.o.members & 0x0000FFFFFFFFFFFFull); }
    const char* GetString() const { return (data_.f.flags & kInlineStrFlag) ? data_.ss.str : GetStringPointer(); }
    SizeType GetStringLength() const { return (data_.f.flags & kInlineStrFlag) ? data_.ss.GetLength() : data_.s.length; }
    Member* MemberBegin();
    Member* MemberEnd();
    bool StringEqual(const Value_141143100& rhs) const
    {
        const SizeType len1 = GetStringLength();
        const SizeType len2 = rhs.GetStringLength();
        if (len1 != len2)
            return false;
        const char* const str1 = GetString();
        const char* const str2 = rhs.GetString();
        if (str1 == str2)
            return true;
        return memcmp(str1, str2, sizeof(char) * len1) == 0;
    }
    Member* FindMemberByValue(const Value_141143100& name);
    Member* FindMember(const char* name);
};

struct Value_141143100::Member
{
    Value_141143100 name;                   // 0x00
    Value_141143100 value;                  // 0x10
};

inline Value_141143100::Member* Value_141143100::MemberBegin() { return GetMembersPointer(); }
inline Value_141143100::Member* Value_141143100::MemberEnd() { return GetMembersPointer() + data_.o.size; }
// The library's FindMember(const GenericValue&) overload.
inline Value_141143100::Member* Value_141143100::FindMemberByValue(const Value_141143100& name)
{
    Member* member = MemberBegin();
    for (; member != MemberEnd(); ++member)
        if (name.StringEqual(member->name))
            break;
    return member;
}

// 0x0000000141142780
Value_141143100::Member* Value_141143100::FindMember(const char* name)
{
    Value_141143100 n(name);
    return FindMemberByValue(n);
}
