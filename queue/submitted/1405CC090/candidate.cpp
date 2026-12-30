// Finds the entity a key belongs to (searching on from the last hit), gives it a new component with the values every such
// component starts with, tells the pool's listeners, and copies the description into it.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vec3_1405C6880 { float fX, fY, fZ; };
extern const Vec3_1405C6880 g_0000000141576DC0;   // 0x0000000141576DC0

// The 0x2C byte component.
struct Element_1405CE3A0
{
    bool b00 = false;                       // 0x00
    float f04 = 1.0f;                       // 0x04
    bool b08 = true;                        // 0x08
    Vec3_1405C6880 v0C = g_0000000141576DC0;   // 0x0C
    float f18 = 10.0f;                      // 0x18
    float f1C = 0.0f;                       // 0x1C
    float f20 = 10.0f;                      // 0x20
    float f24 = 1.0f;                       // 0x24
    bool b28 = false;                       // 0x28
};
struct Source_1405CC090
{
    bool b00;                               // 0x00
    float f04;                              // 0x04
    bool b08;                               // 0x08
    Vec3_1405C6880 v0C;                     // 0x0C
    float f18;                              // 0x18
    float f1C;                              // 0x1C
    float f20;                              // 0x20
    float f24;                              // 0x24
};

// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1405CE3A0>
{
public:
    typedef Element_1405CE3A0 value_type;
    allocator() {}
    Element_1405CE3A0* allocate(size_t n) { return static_cast<Element_1405CE3A0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1405CE3A0), alignof(Element_1405CE3A0))); }
    void deallocate(Element_1405CE3A0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __declspec(noalias) Element_1405CE3A0* std::vector<Element_1405CE3A0>::_Emplace_reallocate<Element_1405CE3A0>(Element_1405CE3A0* const pWhere, Element_1405CE3A0&& tValue);   // 0x00000001405CE3A0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage): the sparse set, the components, and who is told
// about new ones.
struct Storage_1405CC090 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Element_1405CE3A0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Element_1405CE3A0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Element_1405CE3A0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances.begin()[index(nEntity)];
    }
};
struct Pool_1405AD570;
struct Registry_1405AD570
{
    Pool_1405AD570& Assure();   // 0x00000001405AD570
};
struct Entry_1405CC090
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1405CC090
{
    Entry_1405CC090* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1405CC090* begin() const { return pData; }
    Entry_1405CC090* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1405CC090
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1405CC090* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405CC090* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405CC090* Circular(Entry_1405CC090* pBegin, Entry_1405CC090* pEnd, Entry_1405CC090* pHint, unsigned int nKey, const Table_1405CC090* pTable)
{
    Entry_1405CC090* p = pHint;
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

// Copies the description into the entity's new component.
struct Apply_1405CC090
{
    void operator()(const Source_1405CC090& tFrom, Element_1405CE3A0& tTo) const
    {
        tTo.b00 = tFrom.b00;
        tTo.f04 = tFrom.f04;
        tTo.b08 = tFrom.b08;
        tTo.v0C = tFrom.v0C;
        tTo.f18 = tFrom.f18;
        tTo.f1C = tFrom.f1C;
        tTo.f20 = tFrom.f20;
        tTo.f24 = tFrom.f24;
    }
};
struct Visitor_1405CC090
{
    Table_1405CC090* pTable;                // 0x00
    Entry_1405CC090** ppHint;               // 0x08
    const Apply_1405CC090* pApply;          // 0x10

    void sub_00000001405CC090(unsigned int nKey, const Source_1405CC090& tFrom) const;   // 0x00000001405CC090
};

// 0x00000001405CC090
void Visitor_1405CC090::sub_00000001405CC090(unsigned int nKey, const Source_1405CC090& tFrom) const
{
    Table_1405CC090* const p = pTable;
    const Span_1405CC090& t = reinterpret_cast<const Span_1405CC090&>(p->pEntries);
    Entry_1405CC090* const pHint = *ppHint;
    Entry_1405CC090* pStart = t.begin();
    Entry_1405CC090*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1405CC090* const pFirst = rStart;
    Entry_1405CC090* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Storage_1405CC090* const pPool = (Storage_1405CC090*)&((Registry_1405AD570*)pRegistry)->Assure();
        Element_1405CE3A0* const pTo = &pPool->Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        Apply_1405CC090()(tFrom, *pTo);
        // non-original, no code: an empty loop; it leaves the padding before the epilogue that the original has
        for (int nOnce = 1; nOnce; --nOnce) { }
    }
}
