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
struct JsonIterator
{
    const JsonMember* pMember;

    JsonIterator(const MemberIterator_140066420& o) : pMember(o.pMember) {}
    bool operator!=(const JsonIterator& tOther) const { return pMember != tOther.pMember; }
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


struct alignas(16) Vector4_1407B9EA0
{
    float x, y, z, w;
};
void sub_00000001407C3440(Object_140066420** ppValue, const char* szName, Vector4_1407B9EA0* pOut);   // 0x00000001407C3440

#pragma pack(push, 4)
struct Box_1407B9EA0
{
    Vector4_1407B9EA0 vMin;                // 0x00
    Vector4_1407B9EA0 vMax;                // 0x10
};
struct Bounds_1407B9EA0
{
    Box_1407B9EA0 tCurrent;                 // 0x00
    Box_1407B9EA0 tOriginal;                // 0x20
};
#pragma pack(pop)
struct Table_1404E82F0;
Table_1404E82F0* sub_000000014051F3D0(void* pSource);   // 0x000000014051F3D0
// iblis: differs the registry's sub_000000014051F3D0 as a free function; it returns the pool's address either way
Bounds_1407B9EA0* sub_00000001404E8380(Table_1404E82F0* pTable, void* pSource, unsigned int nHandle);   // 0x00000001404E8380
// iblis: differs this unit's component type for the pool's record

inline Vector4_1407B9EA0 ReadVector(Object_140066420* pReader, const char* szName)
{
    Vector4_1407B9EA0 v;
    sub_00000001407C3440(&pReader, szName, &v);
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
inline void Store2(Box_1407B9EA0& t, const __m128& a, const __m128& b) { _mm_storeu_ps(&t.vMin.x, a); _mm_storeu_ps(&t.vMax.x, b); }
inline __m128 Ld(const Vector4_1407B9EA0& v) { return _mm_load_ps(&v.x); }
inline void FillPs(Bounds_1407B9EA0& t, __m128 a, __m128 b)
{
    _mm_storeu_ps(&t.tCurrent.vMin.x, a);
    _mm_storeu_ps(&t.tCurrent.vMax.x, b);
    _mm_storeu_ps(&t.tOriginal.vMin.x, a);
    _mm_storeu_ps(&t.tOriginal.vMax.x, b);
}
inline void FillMax(Bounds_1407B9EA0& t, __m128 b, __m128 a) { FillPs(t, a, b); }
inline void Fill(Bounds_1407B9EA0& t, Vector4_1407B9EA0 a, Vector4_1407B9EA0 b) { t.tCurrent.vMin = a; t.tOriginal.vMin = a; t.tCurrent.vMax = b; t.tOriginal.vMax = b; }
inline void SetMin(Bounds_1407B9EA0* p, Vector4_1407B9EA0 a) { p->tCurrent.vMin = a; p->tOriginal.vMin = a; }
inline void SetMax(Bounds_1407B9EA0* p, Vector4_1407B9EA0 a) { p->tCurrent.vMax = a; p->tOriginal.vMax = a; }
inline Bounds_1407B9EA0& Assure(void* p, unsigned int n) { Table_1404E82F0& t = *sub_000000014051F3D0(p); return *sub_00000001404E8380(&t, p, n); }
// 0x00000001407B9EA0
void sub_00000001407B9EA0(void* pRegistry, unsigned int nEntity, void* pUnused, Object_140066420** ppObject)
{
    ParamHold<void*> tRegistry(pRegistry);
    ParamHold<unsigned int> tEntity(nEntity);
    const JsonIterator tMember = (*ppObject)->FindMember("bounds");
    if (tMember.pMember != (*ppObject)->MemberEnd().pMember && tMember->value.IsObject())
    {
        Object_140066420* const pValue = (Object_140066420*)&tMember->value;
        const Vector4_1407B9EA0 vMin = ReadVector(pValue, "min");
        const Vector4_1407B9EA0 vMax = ReadVector(pValue, "max");
        Table_1404E82F0* const pTable = sub_000000014051F3D0(tRegistry.v);
        Bounds_1407B9EA0* pBounds = sub_00000001404E8380(pTable, tRegistry.v, tEntity.v);
        FillPs(*pBounds, (const __m128&)vMin, (const __m128&)vMax);
    }
}
