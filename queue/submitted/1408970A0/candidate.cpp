// iblis: std:c++17
// Finds the entity a key belongs to (searching on from the last hit) and gives it a decal made from the description.
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Vec3_1408970A0
{
    float x, y, z;
};
// Where a decal's pictures lie in the shared texture; 0xFFFF: it has none.
struct Places_1408970A0
{
    unsigned int n00 = 0xFFFF;                       // 0x00
    unsigned int n04 = 0xFFFF;                       // 0x04
    unsigned int n08 = 0xFFFF;                       // 0x08
    unsigned int n0C = 0xFFFF;                       // 0x0C
    unsigned int n10 = 0xFFFF;                       // 0x10
    unsigned int n14 = 0xFFFF;                       // 0x14
    unsigned int n18 = 0xFFFF;                       // 0x18
    unsigned int n1C = 0xFFFF;                       // 0x1C
};
// What a decal is made of: which of its pictures it has, and the files they are in.
struct Description_1408970A0
{
    unsigned int nFlags = 0;                         // 0x00
    const char* p08 = nullptr;                       // 0x08
    const char* p10 = nullptr;                       // 0x10
    const char* p18 = nullptr;                       // 0x18
    const char* p20 = nullptr;                       // 0x20
};
struct Decal_1408970A0
{
    unsigned long long nHandle;                      // 0x00
    Places_1408970A0 tPlaces;                        // 0x08
};
struct Decals_1408970A0
{
    Decal_1408970A0 Alloc(const Description_1408970A0& t);   // 0x0000000140864540
};
// A string with room for characters of its own.
struct String_1408970A0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                              // 0x18

    const char* c_str() const { return pData; }
};
struct Rest_1408970A0
{
    Vec3_1408970A0 vColor;                           // 0x28
    float f34;                                       // 0x34
    float f38;                                       // 0x38
    float f3C;                                       // 0x3C
    float f40;                                       // 0x40
    float f44;                                       // 0x44
    bool b48;                                        // 0x48
    bool b49;                                        // 0x49
    bool b4A;                                        // 0x4A
    bool b4B;                                        // 0x4B
    bool b4C;                                        // 0x4C
    int n50;                                         // 0x50
    int n54;                                         // 0x54
    int n58;                                         // 0x58
    int n5C;                                         // 0x5C
};
struct Element_140846CF0
{
    Places_1408970A0 tPlaces;                        // 0x00
    long long nHandle = -1;                          // 0x20
    Rest_1408970A0 t28{};                            // 0x28
    int n60 = 0x10;                                  // 0x60
    bool b64 = true;                                 // 0x64

    __forceinline Element_140846CF0() {}
};
struct Source_1408970A0
{
    String_1408970A0 t00;                            // 0x00
    String_1408970A0 tB8;                            // 0xB8
    String_1408970A0 t170;                           // 0x170
    float f228;                                      // 0x228
    float f22C;                                      // 0x22C
    float f230;                                      // 0x230
    int n234;                                        // 0x234
    int n238;                                        // 0x238
    int n23C;                                        // 0x23C
    int n240;                                        // 0x240
    int n244;                                        // 0x244
    bool b248;                                       // 0x248
    bool b249;                                       // 0x249
    bool b24A;                                       // 0x24A
    bool b24B;                                       // 0x24B
    bool b24C;                                       // 0x24C
};
// Makes the entity's decal from the description.
struct Apply_1408970A0
{
    __forceinline bool operator()(unsigned int nEntity, const Source_1408970A0& tFrom, Element_140846CF0& tTo) const
    {
        Description_1408970A0 t;
        t.nFlags |= tFrom.b248 != 0;
        t.nFlags |= tFrom.b249 ? 2 : 0;
        t.nFlags |= tFrom.b24A ? 4 : 0;
        t.nFlags |= tFrom.b24B ? 8 : 0;
        t.nFlags |= tFrom.b24C ? 16 : 0;
        t.nFlags |= 64;
        t.nFlags |= 32;
        t.p08 = tFrom.t00.c_str();
        t.p10 = tFrom.t170.c_str();
        t.p18 = tFrom.tB8.c_str();
        const Decal_1408970A0 tDecal = reinterpret_cast<Decals_1408970A0*>((char*)sub_00000001407EA880() + 0x25F68)->Alloc(t);
        tTo.nHandle = tDecal.nHandle;
        tTo.tPlaces = tDecal.tPlaces;
        tTo.t28.f34 = tFrom.f228;
        tTo.t28.f38 = tFrom.f22C;
        tTo.t28.f40 = 0.0f;
        tTo.t28.f3C = 0.0f;
        tTo.t28.f44 = tFrom.f230;
        tTo.t28.b48 = tFrom.b248 && tTo.tPlaces.n00 != 0xFFFF;
        tTo.t28.b49 = tFrom.b249 && tTo.tPlaces.n08 != 0xFFFF;
        tTo.t28.b4A = tFrom.b24A && tTo.tPlaces.n10 != 0xFFFF;
        tTo.t28.b4B = tFrom.b24B && tTo.tPlaces.n14 != 0xFFFF;
        tTo.t28.b4C = tFrom.b24C && tTo.tPlaces.n18 != 0xFFFF;
        tTo.t28.vColor = Vec3_1408970A0{ 1.0f, 1.0f, 1.0f };
        tTo.t28.n50 = tFrom.n234;
        tTo.t28.n54 = tFrom.n238;
        tTo.t28.n58 = tFrom.n23C;
        tTo.t28.n5C = tFrom.n240;
        tTo.n60 = tFrom.n244;
        return true;
    }
};
typedef Element_140846CF0 Element_1408970A0;
// The pool's components.
struct Vector_1408970A0
{
    void* p[3];

    void emplace_back(const Element_1408970A0& t);   // 0x0000000140899130
    Element_1408970A0& operator[](unsigned long long n) { return static_cast<Element_1408970A0*>(p[0])[n]; }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_140537190 : entt::basic_sparse_set<entt::entity>
{
    Vector_1408970A0 tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Element_1408970A0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.emplace_back(Element_1408970A0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Registry_140537190
{
    Pool_140537190& Assure();   // 0x0000000140537190
};
struct Entry_1408970A0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1408970A0
{
    Entry_1408970A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1408970A0* begin() const { return pData; }
    Entry_1408970A0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1408970A0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1408970A0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408970A0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408970A0* Circular(Entry_1408970A0* pBegin, Entry_1408970A0* pEnd, Entry_1408970A0* pHint, unsigned int nKey, const Table_1408970A0* pTable)
{
    Entry_1408970A0* p = pHint;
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

struct Visitor_1408970A0
{
    Table_1408970A0* pTable;                // 0x00
    Entry_1408970A0** ppHint;               // 0x08

    void sub_00000001408970A0(unsigned int nKey, const Source_1408970A0& tFrom) const;   // 0x00000001408970A0
};

// 0x00000001408970A0
void Visitor_1408970A0::sub_00000001408970A0(unsigned int nKey, const Source_1408970A0& tFrom) const
{
    Table_1408970A0* const p = pTable;
    const Span_1408970A0& t = reinterpret_cast<const Span_1408970A0&>(p->pEntries);
    Entry_1408970A0* const pHint = *ppHint;
    Entry_1408970A0* pStart = t.begin();
    Entry_1408970A0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1408970A0* const pFirst = rStart;
    Entry_1408970A0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_140537190& tPool = ((Registry_140537190*)pRegistry)->Assure();
        Element_1408970A0& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        Apply_1408970A0()(nEntity, tFrom, tTo);
    }
}
