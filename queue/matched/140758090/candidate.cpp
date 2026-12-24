#include <cstring>
struct JsonMember;
inline void* operator new(unsigned long long, void* pWhere) noexcept;
// A RapidJSON value: 16 bytes, the top 16 bits of its second word are flags.
struct JsonValue
{
    union { int nInt; unsigned int nUint; unsigned long long nData; };   // 0x00
    union
    {
        unsigned long long nSecond;         // 0x08
        struct
        {
            unsigned short an08[3];         // 0x08
            unsigned short nFlags;          // 0x0E
        };
    };

    bool IsBool() const { return (nFlags >> 3) & 1; }
    bool IsTrue() const { return nFlags == 10; }
    bool IsNumber() const { return (nFlags >> 4) & 1; }
    bool IsInt() const { return (nFlags >> 5) & 1; }
    bool IsUint() const { return (nFlags >> 6) & 1; }
    double GetDouble() const;   // 0x00000001400C4D20
    bool IsObject() const { return nFlags == 3; }
    bool IsString() const { return (nFlags >> 10) & 1; }
    const char* GetString() const
    {
        return (nFlags & 0x1000) ? (const char*)this : (const char*)(nSecond & 0xFFFFFFFFFFFFull);
    }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct MemberIterator_140066420
{
    JsonMember* pMember;

    MemberIterator_140066420() {}
    MemberIterator_140066420(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    explicit MemberIterator_140066420(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140066420 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
// The iterator over a constant object, made from the other one.
struct ConstMemberIterator
{
    const JsonMember* pMember;

    ConstMemberIterator() {}
    explicit ConstMemberIterator(const JsonMember* p) : pMember(p) {}
    ConstMemberIterator(const ConstMemberIterator& o) : pMember(o.pMember) {}
    ConstMemberIterator(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    bool operator!=(ConstMemberIterator tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
// The iterator made from the one that FindMember returns.
struct JsonIterator_140758090
{
    const JsonMember* pMember;

    JsonIterator_140758090(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    bool operator!=(const JsonIterator_140758090& tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct Object_140066420
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140066420 MemberEnd() { return MemberIterator_140066420(GetMembers() + nCount); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(GetMembers() + nCount); }
    MemberIterator_140066420 FindMember(const char* pName);   // 0x0000000140066420
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140066420&>(*this).FindMember(pName); }
};


inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
inline float GetFloat(Object_140066420* pObject, const char* szName)
{
    const JsonIterator_140758090 tMember = pObject->FindMember(szName);
    if (tMember.pMember != pObject->MemberEnd().pMember)
        return static_cast<float>(tMember->value.GetDouble());
    return 0.0f;
}
struct Vector3_140758090
{
    float x, y, z;
};
extern const Vector3_140758090 g_0000000141578DC8;   // 0x0000000141578DC8
inline Vector3_140758090 Zero() { return g_0000000141578DC8; }
#pragma pack(push, 4)
struct Raw12 { double a; int b; Raw12(const Raw12& o) : a(o.a), b(o.b) {} Raw12(double x, int y) : a(x), b(y) {} Raw12& operator=(const Raw12& o) = default; };
#pragma pack(pop)
inline Raw12 Zero12() { return Raw12(((const Raw12*)&g_0000000141578DC8)->a, ((const Raw12*)&g_0000000141578DC8)->b); }
struct ObjectRef
{
    Object_140066420* pValue;

    MemberIterator_140066420 FindMember(const char* szName) const { return MemberIterator_140066420(pValue->FindMember(szName).pMember); }
    MemberIterator_140066420 MemberEnd() const { return MemberIterator_140066420(pValue->MemberEnd().pMember); }
};

// Reads the named member as {"x", "y", "z"} into the vector and returns true; when there is no such member, returns
// false and zeroes the vector unless told to keep it.
// 0x0000000140758090
bool sub_0000000140758090(Object_140066420** ppObject, const char* szName, Vector3_140758090* pResult, int bKeep)
{
    JsonMember* pFound;
    const JsonIterator_140758090 tMember = *new (&pFound) MemberIterator_140066420((*ppObject)->FindMember(szName));
    if (tMember.pMember != (*ppObject)->MemberEnd().pMember)
    {
        ppObject = (Object_140066420**)&tMember->value;
        Object_140066420* const& pValue = (Object_140066420* const&)ppObject;

        pResult->x = GetFloat(pValue, "x");
        pResult->y = GetFloat(pValue, "y");
        pResult->z = GetFloat(pValue, "z");
        return true;
    }
    if (!bKeep)
        *(Raw12*)pResult = Zero12();
    return false;
}
