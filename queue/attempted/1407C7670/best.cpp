// RapidJSON (MIT): GenericValue::operator== (48-bit pointer build)
#include <cstring>

struct String_14006BE20
{
    union
    {
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nPad;              // 0x04
            unsigned long long nPointer;    // 0x08 (low 48 bits)
        };
        struct
        {
            char aInline[0x0D];             // 0x00
            signed char nInlineSpare;       // 0x0D
            unsigned short wFlags;          // 0x0E
        };
    };

    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x000000014006BE20
static __declspec(noinline) bool sub_000000014006BE20(const String_14006BE20* pLeft, const String_14006BE20* pRight)
{
    unsigned int nLength = pLeft->GetLength();
    if (nLength != pRight->GetLength())
        return false;
    const char* pLeftData = pLeft->GetData();
    const char* pRightData = pRight->GetData();
    if (pLeftData == pRightData)
        return true;
    return memcmp(pLeftData, pRightData, nLength) == 0;
}


struct JsonMember;

template <bool Const>
struct GenericMemberIterator
{
    JsonMember* ptr_;
    GenericMemberIterator() : ptr_() {}
    explicit GenericMemberIterator(JsonMember* p) : ptr_(p) {}
    GenericMemberIterator(const GenericMemberIterator<false>& it) : ptr_(it.ptr_) {}
    GenericMemberIterator& operator++() { ++ptr_; return *this; }
    bool operator==(const GenericMemberIterator& that) const { return ptr_ == that.ptr_; }
    bool operator!=(const GenericMemberIterator& that) const { return ptr_ != that.ptr_; }
    JsonMember* operator->() const { return ptr_; }
};
typedef GenericMemberIterator<false> MemberIterator;
typedef GenericMemberIterator<true> ConstMemberIterator;

struct JsonValue
{
    enum
    {
        kNullType = 0,
        kFalseType = 1,
        kTrueType = 2,
        kObjectType = 3,
        kArrayType = 4,
        kStringType = 5,
        kNumberType = 6,
        kTypeMask = 0x07,
        kDoubleFlag = 0x0200,
    };

    union
    {
        struct
        {
            unsigned int size;
            unsigned int capacity;
            JsonMember* members;
        } o;
        struct
        {
            unsigned int size;
            unsigned int capacity;
            JsonValue* elements;
        } a;
        unsigned long long u64;
        char aRaw[14];
    } data_;                    // +0x00
    // the flags live in the last two bytes of data_
    unsigned short& Flags() { return *(unsigned short*)((char*)this + 0x0E); }
    unsigned short Flags() const { return *(const unsigned short*)((const char*)this + 0x0E); }

    double GetDouble() const;

    int GetType() const { return Flags() & kTypeMask; }
    bool IsDouble() const { return (Flags() & kDoubleFlag) != 0; }
    JsonMember* GetMembersPointer() const { return reinterpret_cast<JsonMember*>(reinterpret_cast<unsigned long long>(data_.o.members) & 0x0000FFFFFFFFFFFFull); }
    JsonValue* GetElementsPointer() const { return reinterpret_cast<JsonValue*>(reinterpret_cast<unsigned long long>(data_.a.elements) & 0x0000FFFFFFFFFFFFull); }
    MemberIterator MemberBegin() { return MemberIterator(GetMembersPointer()); }
    MemberIterator MemberEnd();
    ConstMemberIterator MemberBegin() const { return const_cast<JsonValue&>(*this).MemberBegin(); }
    ConstMemberIterator MemberEnd() const { return const_cast<JsonValue&>(*this).MemberEnd(); }
    MemberIterator FindMember(const JsonValue& name);
    ConstMemberIterator FindMember(const JsonValue& name) const { return const_cast<JsonValue&>(*this).FindMember(name); }
    bool StringEqual(const JsonValue& rhs) const
    {
        return sub_000000014006BE20((const String_14006BE20*)this, (const String_14006BE20*)&rhs);
    }
    const JsonValue& operator[](unsigned int index) const { return GetElementsPointer()[index]; }

    bool operator==(const JsonValue& rhs) const;
    bool operator!=(const JsonValue& rhs) const { return !(*this == rhs); }
};

struct JsonMember
{
    JsonValue name;             // 0x00
    JsonValue value;            // 0x10
};

// 0x00000001400DC530
static __declspec(noinline) double sub_00000001400DC530(const JsonValue* pThis)
{
    const unsigned short flags = pThis->Flags();
    if ((flags & 0x0200) != 0) return *(const double*)&pThis->data_;
    if ((flags & 0x0020) != 0) return *(const int*)&pThis->data_;
    if ((flags & 0x0040) != 0) return *(const unsigned int*)&pThis->data_;
    if ((flags & 0x0080) != 0) return static_cast<double>(*(const __int64*)&pThis->data_);
    return static_cast<double>(pThis->data_.u64);
}
inline double JsonValue::GetDouble() const
{
    return sub_00000001400DC530(this);
}

inline MemberIterator JsonValue::MemberEnd()
{
    return MemberIterator(GetMembersPointer() + data_.o.size);
}

inline MemberIterator JsonValue::FindMember(const JsonValue& name)
{
    MemberIterator member = MemberBegin();
    for (; member != MemberEnd(); ++member)
        if (name.StringEqual(member->name))
            break;
    return member;
}

// 0x00000001407C7670
bool JsonValue::operator==(const JsonValue& rhs) const
{
    if (GetType() != rhs.GetType())
        return false;

    switch (GetType())
    {
    case kObjectType:
        if (data_.o.size != rhs.data_.o.size)
            return false;
        for (ConstMemberIterator lhsMemberItr = MemberBegin(); lhsMemberItr != MemberEnd(); ++lhsMemberItr)
        {
            ConstMemberIterator rhsMemberItr = rhs.FindMember(lhsMemberItr->name);
            if (rhsMemberItr == rhs.MemberEnd() || lhsMemberItr->value != rhsMemberItr->value)
                return false;
        }
        return true;

    case kArrayType:
        if (data_.a.size != rhs.data_.a.size)
            return false;
        for (unsigned int i = 0; i < data_.a.size; i++)
            if ((*this)[i] != rhs[i])
                return false;
        return true;

    case kStringType:
        return StringEqual(rhs);

    case kNumberType:
        if (IsDouble() || rhs.IsDouble())
        {
            double a = GetDouble();
            double b = rhs.GetDouble();
            return a >= b && a <= b;
        }
        else
            return data_.u64 == rhs.data_.u64;

    default:
        return true;
    }
}
