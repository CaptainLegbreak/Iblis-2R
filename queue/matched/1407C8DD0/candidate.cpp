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
    double GetDouble() const;   // 0x00000001400DC530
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
struct MemberIterator_140069470
{
    JsonMember* pMember;

    MemberIterator_140069470() {}
    MemberIterator_140069470(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    explicit MemberIterator_140069470(JsonMember* p) : pMember(p) {}
    bool operator!=(MemberIterator_140069470 tOther) const { return pMember != tOther.pMember; }
    JsonMember* operator->() const { return pMember; }
};
// The iterator over a constant object, made from the other one.
struct ConstMemberIterator
{
    const JsonMember* pMember;

    ConstMemberIterator() {}
    explicit ConstMemberIterator(const JsonMember* p) : pMember(p) {}
    ConstMemberIterator(const ConstMemberIterator& o) : pMember(o.pMember) {}
    ConstMemberIterator(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    bool operator!=(ConstMemberIterator tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
// The iterator made from the one that FindMember returns.
struct JsonIterator_1407C8DD0
{
    const JsonMember* pMember;

    JsonIterator_1407C8DD0(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    bool operator!=(const JsonIterator_1407C8DD0& tOther) const { return pMember != tOther.pMember; }
    const JsonMember* operator->() const { return pMember; }
};
struct Object_140069470
{
    unsigned int nCount;                    // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08 (low 48 bits)

    JsonMember* GetMembers() const { return (JsonMember*)(nMembers & 0xFFFFFFFFFFFFull); }
    MemberIterator_140069470 MemberEnd() { return MemberIterator_140069470(GetMembers() + nCount); }
    ConstMemberIterator MemberEnd() const { return ConstMemberIterator(GetMembers() + nCount); }
    MemberIterator_140069470 FindMember(const char* pName);   // 0x0000000140069470
    ConstMemberIterator FindMember(const char* pName) const { return const_cast<Object_140069470&>(*this).FindMember(pName); }
};


inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
inline float GetFloat(Object_140069470* pObject, const char* szName)
{
    const JsonIterator_1407C8DD0 tMember = pObject->FindMember(szName);
    if (tMember.pMember != pObject->MemberEnd().pMember)
        return static_cast<float>(tMember->value.GetDouble());
    return 0.0f;
}
struct Vector3_1407C8DD0
{
    float x, y, z;
};
extern const Vector3_1407C8DD0 g_000000014165AB68;   // 0x000000014165AB68
inline Vector3_1407C8DD0 Zero() { return g_000000014165AB68; }
#pragma pack(push, 4)
struct Raw12 { double a; int b; Raw12(const Raw12& o) : a(o.a), b(o.b) {} Raw12(double x, int y) : a(x), b(y) {} Raw12& operator=(const Raw12& o) = default; };
#pragma pack(pop)
inline Raw12 Zero12() { return Raw12(((const Raw12*)&g_000000014165AB68)->a, ((const Raw12*)&g_000000014165AB68)->b); }
struct ObjectRef
{
    Object_140069470* pValue;

    MemberIterator_140069470 FindMember(const char* szName) const { return MemberIterator_140069470(pValue->FindMember(szName).pMember); }
    MemberIterator_140069470 MemberEnd() const { return MemberIterator_140069470(pValue->MemberEnd().pMember); }
};

// Reads the named member as {"x", "y", "z"} into the vector and returns true; when there is no such member, returns
// false and zeroes the vector unless told to keep it.
// 0x00000001407C8DD0
bool sub_00000001407C8DD0(Object_140069470** ppObject, const char* szName, Vector3_1407C8DD0* pResult, int bKeep)
{
    JsonMember* pFound;
    const JsonIterator_1407C8DD0 tMember = *new (&pFound) MemberIterator_140069470((*ppObject)->FindMember(szName));
    if (tMember.pMember != (*ppObject)->MemberEnd().pMember)
    {
        ppObject = (Object_140069470**)&tMember->value;
        Object_140069470* const& pValue = (Object_140069470* const&)ppObject;

        pResult->x = GetFloat(pValue, "x");
        pResult->y = GetFloat(pValue, "y");
        pResult->z = GetFloat(pValue, "z");
        return true;
    }
    if (!bKeep)
        *(Raw12*)pResult = Zero12();
    return false;
}
