#include <emmintrin.h>
#include <cstring>
struct JsonMember;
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
struct JsonIterator
{
    const JsonMember* pMember;

    JsonIterator(const MemberIterator_140069470& o) : pMember(o.pMember) {}
    bool operator!=(const JsonIterator& tOther) const { return pMember != tOther.pMember; }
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


struct alignas(16) Vector4_14082AFE0
{
    float x, y, z, w;
};
void sub_0000000140834580(Object_140069470** ppValue, const char* szName, Vector4_14082AFE0* pOut);   // 0x0000000140834580

#pragma pack(push, 4)
struct Box_14082AFE0
{
    Vector4_14082AFE0 vMin;                // 0x00
    Vector4_14082AFE0 vMax;                // 0x10
};
struct Bounds_14082AFE0
{
    Box_14082AFE0 tCurrent;                 // 0x00
    Box_14082AFE0 tOriginal;                // 0x20
};
#pragma pack(pop)
struct Table_140556B90;
Table_140556B90* sub_000000014058DDA0(void* pSource);   // 0x000000014058DDA0
// iblis: differs the registry's sub_000000014058DDA0 as a free function; it returns the pool's address either way
Bounds_14082AFE0* sub_0000000140556C20(Table_140556B90* pTable, void* pSource, unsigned int nHandle);   // 0x0000000140556C20
// iblis: differs this unit's component type for the pool's record

inline Vector4_14082AFE0 ReadVector(Object_140069470* pReader, const char* szName)
{
    Vector4_14082AFE0 v;
    sub_0000000140834580(&pReader, szName, &v);
    return v;
}
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

#pragma pack(push, 4)
struct F4 { float f[4]; F4() {} F4(const __m128& v) { _mm_storeu_ps(f, v); } };
struct Bounds2 { F4 a, b, c, d; Bounds2(const __m128& x, const __m128& y) : a(x), b(y), c(x), d(y) {} };
struct Box2 { F4 a, b; Box2(const __m128& x, const __m128& y) : a(x), b(y) {} };
struct Two2 { Box2 a, b; Two2(const __m128& x, const __m128& y) : a(x, y), b(a) {} };
#pragma pack(pop)
inline void Store2(Box_14082AFE0& t, const __m128& a, const __m128& b) { _mm_storeu_ps(&t.vMin.x, a); _mm_storeu_ps(&t.vMax.x, b); }
inline __m128 Ld(const Vector4_14082AFE0& v) { return _mm_load_ps(&v.x); }
inline void FillPs(Bounds_14082AFE0& t, __m128 a, __m128 b)
{
    _mm_storeu_ps(&t.tCurrent.vMin.x, a);
    _mm_storeu_ps(&t.tCurrent.vMax.x, b);
    _mm_storeu_ps(&t.tOriginal.vMin.x, a);
    _mm_storeu_ps(&t.tOriginal.vMax.x, b);
}
inline void FillMax(Bounds_14082AFE0& t, __m128 b, __m128 a) { FillPs(t, a, b); }
inline void Fill(Bounds_14082AFE0& t, Vector4_14082AFE0 a, Vector4_14082AFE0 b) { t.tCurrent.vMin = a; t.tOriginal.vMin = a; t.tCurrent.vMax = b; t.tOriginal.vMax = b; }
inline void SetMin(Bounds_14082AFE0* p, Vector4_14082AFE0 a) { p->tCurrent.vMin = a; p->tOriginal.vMin = a; }
inline void SetMax(Bounds_14082AFE0* p, Vector4_14082AFE0 a) { p->tCurrent.vMax = a; p->tOriginal.vMax = a; }
inline Bounds_14082AFE0& Assure(void* p, unsigned int n) { Table_140556B90& t = *sub_000000014058DDA0(p); return *sub_0000000140556C20(&t, p, n); }
// 0x000000014082AFE0
void sub_000000014082AFE0(void* pRegistry, unsigned int nEntity, void* pUnused, Object_140069470** ppObject)
{
    ParamHold<void*> tRegistry(pRegistry);
    ParamHold<unsigned int> tEntity(nEntity);
    const JsonIterator tMember = (*ppObject)->FindMember("bounds");
    if (tMember.pMember != (*ppObject)->MemberEnd().pMember && tMember->value.IsObject())
    {
        Object_140069470* const pValue = (Object_140069470*)&tMember->value;
        const Vector4_14082AFE0 vMin = ReadVector(pValue, "min");
        const Vector4_14082AFE0 vMax = ReadVector(pValue, "max");
        Table_140556B90* const pTable = sub_000000014058DDA0(tRegistry.v);
        Bounds_14082AFE0* pBounds = sub_0000000140556C20(pTable, tRegistry.v, tEntity.v);
        FillPs(*pBounds, (const __m128&)vMin, (const __m128&)vMax);
    }
}
