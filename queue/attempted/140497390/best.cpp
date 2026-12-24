// iblis: std:c++17
#include <cstring>
#include <new>
// The verified bodies of the member look-up and of the comparison it calls, kept in this unit so that the compiler
// knows which registers they leave alone, as link-time code generation did.
namespace
{
struct String_140066B50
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

    void SetPointer(const char* p) { nPointer = (nPointer & 0xFFFF000000000000ull) | (unsigned long long)p; }
    void SetLength(unsigned long long n) { nLength = (unsigned int)n; }
    unsigned short IsInline() const { return wFlags & 0x1000; }
    unsigned int GetLength() const { return IsInline() ? 13 - nInlineSpare : nLength; }
    const char* GetData() const { return IsInline() ? aInline : (const char*)(nPointer & 0xFFFFFFFFFFFFull); }
};

// The verified body of 0x0000000140066B50, here because the caller was compiled knowing it (LTCG).
// Compares two small-buffer strings for equality: lengths first, then the same buffer, then the bytes.
// 0x0000000140066B50
static __declspec(noinline) bool sub_0000000140066B50(const String_140066B50* pLeft, const String_140066B50* pRight)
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




// One name/value pair of an object value.
struct Member_140066420
{
    String_140066B50 tName;     // 0x00
    String_140066B50 tValue;    // 0x10
};

class ConstMemberIterator_140066420;
class MemberIterator_140066420
{
public:
    MemberIterator_140066420() : pMember(0) {}
    explicit MemberIterator_140066420(Member_140066420* p) : pMember(p) {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    MemberIterator_140066420& operator++() { ++pMember; return *this; }
    bool operator!=(ConstMemberIterator_140066420 tOther) const;
    Member_140066420* operator->() const { return pMember; }

    Member_140066420* pMember;
};
class ConstMemberIterator_140066420
{
public:
    ConstMemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    const Member_140066420* pMember;
};
inline bool MemberIterator_140066420::operator!=(ConstMemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }

// An object value: its member count and capacity, and a 48-bit pointer to its members.
struct Object_140066420
{
    unsigned int nCount;            // 0x00
    unsigned int nCapacity;         // 0x04
    unsigned long long nMembers;    // 0x08 (low 48 bits)

    Member_140066420* GetMembers() const { return (Member_140066420*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberBegin() const { return MemberIterator_140066420(GetMembers()); }
    MemberIterator_140066420 MemberEnd() const { return MemberIterator_140066420(GetMembers() + nCount); }

    MemberIterator_140066420 FindMemberByName(const String_140066B50& tName)
    {
        MemberIterator_140066420 tMember = MemberBegin();
        for (; tMember != MemberEnd(); ++tMember)
            if (sub_0000000140066B50(&tName, &tMember->tName))
                break;
        return tMember;
    }

    __declspec(noinline) MemberIterator_140066420 FindMember(const char* pName);
};

// GenericValue::FindMember(const Ch*): finds the member with the given name, or returns the end of the members.
// 0x0000000140066420
MemberIterator_140066420 Object_140066420::FindMember(const char* pName)
{
    String_140066B50 tName = {};
    tName.wFlags = 0x405;
    tName.nPointer = (tName.nPointer & 0xFFFF000000000000ull) | (unsigned long long)pName;
    tName.nLength = (unsigned int)strlen(pName);
    return FindMemberByName(tName);
}
}
#include <new>
// RapidJSON's values, as far as they are used here.
template <bool bConst, class T> struct MaybeAddConst { typedef T Type; };
template <class T> struct MaybeAddConst<true, T> { typedef const T Type; };
struct JsonValue;
struct JsonMember;
template <bool bConst>
struct JsonMemberIterator
{
    typedef typename MaybeAddConst<bConst, JsonMember>::Type ValueType;
    typedef JsonMemberIterator<false> NonConstIterator;
    typedef JsonMemberIterator<true> ConstIterator;

    ValueType* ptr_;

    __forceinline JsonMemberIterator() {}
    __forceinline JsonMemberIterator(const NonConstIterator& it) : ptr_(it.ptr_) {}
    __forceinline JsonMemberIterator& operator=(const NonConstIterator& it) { ptr_ = it.ptr_; return *this; }
    __forceinline explicit JsonMemberIterator(ValueType* p) : ptr_(p) {}
    __forceinline bool operator==(ConstIterator that) const { return ptr_ == that.ptr_; }
    __forceinline bool operator!=(ConstIterator that) const { return ptr_ != that.ptr_; }
    __forceinline ValueType* operator->() const { return ptr_; }
};
typedef JsonMemberIterator<false> MemberIterator;
struct JsonValue
{
    union
    {
        int nInt;                           // 0x00
        unsigned int nSize;                 // 0x00
    };
    union
    {
        unsigned long long pElements;       // 0x08
        struct { unsigned short an08[3]; unsigned short nFlags; };   // 0x0E
    };

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(pElements & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + nSize; }
    __forceinline JsonValue& operator[](unsigned int nIndex) const { return Begin()[nIndex]; }
    __forceinline JsonMember* GetMembersPointer() const { return reinterpret_cast<JsonMember*>(pElements & 0xFFFFFFFFFFFFull); }
    __forceinline bool IsInt() const { return (nFlags & 0x20) != 0; }
    __forceinline int GetInt() const { return nInt; }
    __forceinline bool IsString() const { return (nFlags >> 10) & 1; }
    __forceinline const char* GetString() const { return (nFlags & 0x1000) ? reinterpret_cast<const char*>(this) : reinterpret_cast<const char*>(pElements & 0xFFFFFFFFFFFFull); }
    __forceinline MemberIterator FindMember(const char* szName) { const MemberIterator_140066420 t = reinterpret_cast<Object_140066420*>(this)->FindMember(szName); return MemberIterator(reinterpret_cast<const MemberIterator&>(t)); }
    __forceinline MemberIterator MemberEnd();
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10

    __forceinline MemberIterator EndOfValue() const { return MemberIterator(reinterpret_cast<JsonMember*>(value.pElements & 0xFFFFFFFFFFFFull) + value.nSize); }
};
__forceinline MemberIterator JsonValue::MemberEnd() { return MemberIterator(GetMembersPointer() + nSize); }

// A value that is known to be an object.
struct JsonObject
{
    JsonValue& value_;                      // 0x00

    __forceinline JsonObject(JsonValue& tValue) : value_(tValue) {}
    __forceinline JsonObject(const JsonObject& rhs) : value_(rhs.value_) {}
    __forceinline MemberIterator FindMember(const char* szName) const { return value_.FindMember(szName); }
    __forceinline MemberIterator MemberEnd() const { return value_.MemberEnd(); }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a buffer of its own for 31 characters; the capacity's top bit marks that buffer.
struct LongString
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[32];                      // 0x18

    LongString(const char* szText);   // 0x0000000140142F00
    // iblis: differs the string's constructor, written as one
    __forceinline ~LongString()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A string with a buffer of its own for 15 characters; the capacity's top bit marks that buffer.
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
    __forceinline ~String_000000014005D040()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct String_14007A040
{
    char aData[0x28];

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_1400357E0;
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

// A member's name.
struct NameRef
{
    const char* s;                          // 0x00

    __forceinline explicit NameRef(const char* sz) : s(sz) {}
};

// Reads the "license" text of an object's member into a string, empty when there is none; leaves it as it is when there is no such member.
// 0x0000000140497390
void sub_0000000140497390(void* pUnused, JsonValue& tObject, const char* szName, String_14007A040* pResult)
{
    const NameRef tName(szName);
    MemberIterator t;
    JsonMember* pMember = reinterpret_cast<JsonMember*>(&tObject);
    new (&t) MemberIterator(reinterpret_cast<JsonValue*>(pMember)->FindMember(tName.s));
    if (t != reinterpret_cast<JsonValue*>(pMember)->MemberEnd())
    {
        pMember = t.ptr_;
        MemberIterator& tText = t;
        new (&t) MemberIterator(pMember->value.FindMember("license"));
        if (tText != pMember->EndOfValue() && tText->value.IsString())
        {
            String_000000014005D040 tMoved(reinterpret_cast<String_000000014005D040&&>(static_cast<LongString&&>(LongString(tText->value.GetString()))));
            pResult->MoveFrom(reinterpret_cast<String_14007A040&>(tMoved));
        }
        else
            sub_00000001400648B0(reinterpret_cast<String_1400357E0*>(pResult), nullptr, 0);
    }
}
