// 0x0000000140A0DF30  rapidjson document.h
// D2R-only: rapidjson 1.1's GenericValue::HasMember(const char*) (48-bit pointer optimisation): the name becomes a
// const string reference (asserted non-null, document.h line 334; its length taken when stored) looked up with FindMember (0x14007BA60) and
// compared with MemberEnd (asserts IsObject, line 1164).

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

#define RAPIDJSON_ASSERT(x, line, text) \
    do { if (!(x)) { if ([](...) -> bool { \
        static D2DetailedAssertSite site = { "package_cache\\RapidJSON\\1.1.0.3\\include\\rapidjson\\document.h", line, "", "Assertion Failed", text }; \
        return D2_ReportDetailedAssert(&site); }()) __debugbreak(); } } while (0)

typedef unsigned int SizeType;
extern "C" unsigned long long __cdecl strlen(const char* szString);
#pragma intrinsic(strlen)

struct JsonMember;

enum
{
    kObjectFlag = 3,
    kConstStringFlag = 0x405,
};

struct JsonStringRef
{
    const char* s;

    explicit JsonStringRef(const char* str) : s(str)
    {
        RAPIDJSON_ASSERT(str != 0, 334, "BC_ASSERT: str != 0");
    }

    SizeType GetLength() const
    {
        return static_cast<SizeType>(strlen(s));
    }
};

struct JsonValue
{
    union Data
    {
        struct
        {
            SizeType length;
            SizeType hashcode;
            const char* str;
        } s;
        struct
        {
            SizeType size;
            SizeType capacity;
            JsonMember* members;
        } o;
        struct
        {
            char payload[14];
            unsigned short flags;
        } f;
    } data_;

    explicit JsonValue(JsonStringRef s) : data_()
    {
        data_.f.flags = kConstStringFlag;
        data_.s.str = reinterpret_cast<const char*>((reinterpret_cast<unsigned long long>(data_.s.str) & 0xFFFF000000000000) | reinterpret_cast<unsigned long long>(s.s));
        data_.s.length = s.GetLength();
    }

    bool IsObject() const { return data_.f.flags == kObjectFlag; }

    struct MemberIterator
    {
        JsonMember* ptr_;

        MemberIterator() : ptr_(nullptr) {}
        explicit MemberIterator(JsonMember* p) : ptr_(p) {}
        bool operator!=(MemberIterator that) const { return ptr_ != that.ptr_; }
    };

    MemberIterator FindMember(const JsonValue& name);   // 0x000000014007BA60

    MemberIterator FindMember(const char* name)
    {
        JsonValue n((JsonStringRef(name)));
        return FindMember(n);
    }

    MemberIterator MemberEnd();

    JsonMember* GetMembersPointer() const
    {
        return reinterpret_cast<JsonMember*>(reinterpret_cast<unsigned long long>(data_.o.members) & 0x0000FFFFFFFFFFFF);
    }

    bool HasMember(const char* name);
};

struct JsonMember
{
    JsonValue name;                                    // +0x00
    JsonValue value;                                   // +0x10
};

inline JsonValue::MemberIterator JsonValue::MemberEnd()
{
    RAPIDJSON_ASSERT(IsObject(), 1164, "BC_ASSERT: IsObject()");
    return MemberIterator(GetMembersPointer() + data_.o.size);
}

// 0x0000000140A0DF30
bool JsonValue::HasMember(const char* name)
{
    const MemberIterator it = FindMember(name);
    return it != MemberEnd();
}
