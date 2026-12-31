// iblis: std:c++17
// Finds the entity a key belongs to (searching on from the last hit), gives it a component and copies the description into it.
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Vec3_1408984F0
{
    float x, y, z;
};
// A string with room for N - 1 characters of its own; the capacity's top bit is set while the text is there.
template <int N, int nRoom> struct String_1408984F0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[nRoom];            // 0x18

    __forceinline String_1408984F0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000000ull | (N - 1);
    }
    __forceinline String_1408984F0& operator=(const String_1408984F0& t)
    {
        if (this != &t)
            ((String_1400357E0*)this)->assign(t.pData, t.nSize);
        return *this;
    }
};
struct Shared_1408984F0
{
    void* pObject = nullptr;
    void* pControl = nullptr;
};
struct Place_1408984F0
{
    Vec3_1408984F0 v00;                              // 0x00
    Vec3_1408984F0 v0C;                              // 0x0C
};
struct __declspec(align(16)) Vec4_1408984F0
{
    float x, y, z, w;
    __forceinline Vec4_1408984F0() {}
    __forceinline Vec4_1408984F0(float fX, float fY, float fZ, float fW) : x(fX), y(fY), z(fZ), w(fW) {}
    __forceinline Vec4_1408984F0& operator=(__m128 v) { _mm_store_ps(&x, v); return *this; }
};
struct Two_1408984F0
{
    int n0;                                          // 0x00
    int n4;                                          // 0x04
};
struct Flags_1408984F0
{
    bool b0 = false, b1 = false, b2 = false, b3 = false, b4 = false;
};
struct Play_1408984F0
{
    float f0;                                        // 0x00
    Flags_1408984F0 t4;                              // 0x04
};
struct Object_1408984F0
{
    Place_1408984F0 t00{};                           // 0x00
    String_1408984F0<0x9B, 0xA0> t18;                // 0x18
    Two_1408984F0 tD0{};                             // 0xD0
    Shared_1408984F0 tD8;                            // 0xD8
    String_1408984F0<0x40, 0x40> tE8;                // 0xE8
    Vec4_1408984F0 v140 = { 0.0f, 0.0f, 1.0f, 0.0f };   // 0x140
    Play_1408984F0 t150{};                           // 0x150

    __forceinline Object_1408984F0() { v140 = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f); t150.f0 = 0.0f; }
    Object_1408984F0(Object_1408984F0&& tOther);     // 0x00000001405332A0
    ~Object_1408984F0();                             // 0x0000000140533370
};
struct Source_1408984F0
{
    Vec3_1408984F0 v00;                              // 0x00
    Vec3_1408984F0 v0C;                              // 0x0C
    String_1408984F0<0x9B, 0xA0> t18;                // 0x18
    int nD0;                                         // 0xD0
    char padD4[0x14];
    String_1408984F0<0x40, 0x40> tE8;                // 0xE8
    bool b140;                                       // 0x140
    bool b141;                                       // 0x141
    bool b142;                                       // 0x142
    bool b143;                                       // 0x143
    bool b144;                                       // 0x144
};
typedef Object_1408984F0 Element_1408984F0;
template<> template<> Element_1408984F0* std::vector<Element_1408984F0>::_Emplace_reallocate<Element_1408984F0>(Element_1408984F0* const pWhere, Element_1408984F0&& tValue);   // 0x0000000140899910
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_14053A190 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Element_1408984F0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Element_1408984F0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Element_1408984F0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Registry_14053A190
{
    Pool_14053A190& Assure();   // 0x000000014053A190
};
struct Entry_1408984F0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1408984F0
{
    Entry_1408984F0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1408984F0* begin() const { return pData; }
    Entry_1408984F0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1408984F0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1408984F0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408984F0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408984F0* Circular(Entry_1408984F0* pBegin, Entry_1408984F0* pEnd, Entry_1408984F0* pHint, unsigned int nKey, const Table_1408984F0* pTable)
{
    Entry_1408984F0* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

struct Visitor_1408984F0
{
    Table_1408984F0* pTable;                // 0x00
    Entry_1408984F0** ppHint;               // 0x08

    void sub_00000001408984F0(unsigned int nKey, const Source_1408984F0& tFrom) const;   // 0x00000001408984F0
};

// 0x00000001408984F0
void Visitor_1408984F0::sub_00000001408984F0(unsigned int nKey, const Source_1408984F0& tFrom) const
{
    Table_1408984F0* const p = pTable;
    const Span_1408984F0& t = reinterpret_cast<const Span_1408984F0&>(p->pEntries);
    Entry_1408984F0* const pHint = *ppHint;
    Entry_1408984F0* pStart = t.begin();
    Entry_1408984F0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1408984F0* const pFirst = rStart;
    Entry_1408984F0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        void* const pRegistry = pTable->pRegistry;
        const unsigned int nEntity = pEntry->nEntity;
        Pool_14053A190& tPool = ((Registry_14053A190*)pRegistry)->Assure();
        Element_1408984F0& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        tTo.t00.v00 = tFrom.v00;
        tTo.t00.v0C = tFrom.v0C;
        tTo.t18 = tFrom.t18;
        tTo.tD0.n0 = tFrom.nD0;
        tTo.tE8 = tFrom.tE8;
        tTo.t150.t4 = Flags_1408984F0{ tFrom.b140, tFrom.b141, tFrom.b142, tFrom.b143, tFrom.b144 };
        // non-original, no code: an empty loop; it leaves the padding before the epilogue that the original has
        for (int nOnce = 1; nOnce; --nOnce) {}
    }
}
