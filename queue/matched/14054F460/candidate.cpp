// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct RefCount_14054F460
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};

struct Weak_14054F460
{
    void* p;                                // 0x00
    RefCount_14054F460* pRep;               // 0x08

    Weak_14054F460(const Weak_14054F460& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    ~Weak_14054F460()
    {
        if (pRep && pRep->nWeaks.fetch_sub(1) == 1)
            pRep->DeleteThis();
    }
};

struct Payload_14054F460
{
    alignas(8) char aData[0x318];

    Payload_14054F460(const Payload_14054F460& t);   // 0x00000001405628A0
};

struct Component_14054F460
{
    Payload_14054F460 tPayload;              // 0x000
    Weak_14054F460 tObject;                  // 0x318

    Component_14054F460(const Component_14054F460& t) : tPayload(t.tPayload), tObject(t.tObject) {}
};

template<> template<> Component_14054F460* std::vector<Component_14054F460>::_Emplace_reallocate<const Component_14054F460&>(Component_14054F460* const pWhere, const Component_14054F460& tValue);   // 0x0000000140559240

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14054F460 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14054F460> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14054F460& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_1405212C0;
struct Registry_1405212C0
{
    Pool_1405212C0& Assure();   // 0x00000001405212C0
};

struct Entry_14054F460
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14054F460
{
    void* pUnk00;                           // 0x00
    Registry_1405212C0* pRegistry;          // 0x08
    Entry_14054F460* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14054F460* End() const { return pEntries + nEntries; }
};

struct Span_14054F460
{
    Entry_14054F460* pData;
    unsigned long long nSize;
    Entry_14054F460* begin() const { return pData; }
    Entry_14054F460* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14054F460* Circular(Entry_14054F460* pBegin, Entry_14054F460* pEnd, Entry_14054F460* pHint, int nKey, const Table_14054F460* pTable)
{
    Entry_14054F460* p = pHint;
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

// What each call of the visitor shares: the table, and where its last search ended. It gives the component to the entity
// the key stands for.
struct Visit_14054F460
{
    Table_14054F460* pTable;                // 0x00
    Entry_14054F460** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_14054F460& tComponent) const
    {
        Table_14054F460* p = pTable;
        const Span_14054F460& t = reinterpret_cast<const Span_14054F460&>(p->pEntries);
        Entry_14054F460* const pHint = *ppHint;
        Entry_14054F460* const pFirst = t.begin();
        Entry_14054F460* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_1405212C0* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_14054F460&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x000000014054F460
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14054F460>::each<Visit_14054F460>(Visit_14054F460) const;
