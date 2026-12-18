// 0x0000000140190940  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): reads a three-float vector from a rapidjson object: members "x", "y" and "z", each
// through FindMember (0x14007BA60) and MemberEnd (IsObject assert, document.h line 1164), read with 0x140149EA0 when
// present, else 0. rapidjson 1.1 (MIT) shapes as in 0x140A0DF30.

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

namespace rapidjson
{
class GenericValue;
}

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

    struct ConstMemberIterator
    {
        const JsonMember* ptr_;

        ConstMemberIterator() : ptr_(nullptr) {}
        explicit ConstMemberIterator(const JsonMember* p) : ptr_(p) {}
        ConstMemberIterator(const MemberIterator& it) : ptr_(it.ptr_) {}
        bool operator!=(ConstMemberIterator that) const { return ptr_ != that.ptr_; }
        const JsonMember* operator->() const { return ptr_; }
    };

    MemberIterator FindMember(const JsonValue& name);   // 0x000000014007BA60

    MemberIterator FindMember(const char* name)
    {
        JsonValue n((JsonStringRef(name)));
        return FindMember(n);
    }

    ConstMemberIterator FindMember(const char* name) const
    {
        return const_cast<JsonValue&>(*this).FindMember(name);
    }

    ConstMemberIterator MemberEnd() const;

    JsonMember* GetMembersPointer() const
    {
        return reinterpret_cast<JsonMember*>(reinterpret_cast<unsigned long long>(data_.o.members) & 0x0000FFFFFFFFFFFF);
    }

};

struct JsonMember
{
    JsonValue name;                                    // +0x00
    JsonValue value;                                   // +0x10
};

inline JsonValue::ConstMemberIterator JsonValue::MemberEnd() const
{
    RAPIDJSON_ASSERT(IsObject(), 1164, "BC_ASSERT: IsObject()");
    return ConstMemberIterator(GetMembersPointer() + data_.o.size);
}

struct D2Vec3Strc
{
    float fX;                                        // +0x00
    float fY;                                        // +0x04
    float fZ;                                        // +0x08
};

struct JsonFloatReader
{
};

float sub_0000000140149EA0(void* pUnused, const rapidjson::GenericValue& tValue);   // 0x0000000140149EA0

struct TargetingController
{
    D2Vec3Strc ReadVector(const JsonValue& tJson);
};

// 0x0000000140190940
D2Vec3Strc TargetingController::ReadVector(const JsonValue& tJson)
{
    D2Vec3Strc tVector;
    JsonFloatReader tReaderX;
    JsonFloatReader tReaderZ;
    JsonFloatReader tReaderY;

    JsonValue tNameX((JsonStringRef("x")));
    const JsonValue::MemberIterator itFoundX = const_cast<JsonValue&>(tJson).FindMember(tNameX);
    const JsonValue::ConstMemberIterator itX = itFoundX;
    tVector.fX = itX != tJson.MemberEnd() ? sub_0000000140149EA0(&tReaderX, reinterpret_cast<const rapidjson::GenericValue&>(itX->value)) : 0.0f;
    JsonValue tNameY((JsonStringRef("y")));
    const JsonValue::MemberIterator itFoundY = const_cast<JsonValue&>(tJson).FindMember(tNameY);
    const JsonValue::ConstMemberIterator itY = itFoundY;
    if (itY != tJson.MemberEnd())
        tVector.fY = sub_0000000140149EA0(&tReaderY, reinterpret_cast<const rapidjson::GenericValue&>(itY->value));
    else
        tVector.fY = 0.0f;
    JsonValue tNameZ((JsonStringRef("z")));
    const JsonValue::MemberIterator itFoundZ = const_cast<JsonValue&>(tJson).FindMember(tNameZ);
    const JsonValue::ConstMemberIterator itZ = itFoundZ;
    tVector.fZ = itZ != tJson.MemberEnd() ? sub_0000000140149EA0(&tReaderZ, reinterpret_cast<const rapidjson::GenericValue&>(itZ->value)) : 0.0f;
    return tVector;
}
