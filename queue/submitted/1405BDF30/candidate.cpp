// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct RefCount_1405BDF30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};

struct Weak_1405BDF30
{
    void* p;                                // 0x00
    RefCount_1405BDF30* pRep;               // 0x08

    Weak_1405BDF30(const Weak_1405BDF30& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    ~Weak_1405BDF30()
    {
        if (pRep && pRep->nWeaks.fetch_sub(1) == 1)
            pRep->DeleteThis();
    }
};

struct Payload_1405BDF30
{
    alignas(8) char aData[0x318];

    Payload_1405BDF30(const Payload_1405BDF30& t);   // 0x00000001405D1450
};

struct Component_1405BDF30
{
    Payload_1405BDF30 tPayload;              // 0x000
    Weak_1405BDF30 tObject;                  // 0x318

    Component_1405BDF30(const Component_1405BDF30& t) : tPayload(t.tPayload), tObject(t.tObject) {}
};

template<> template<> Component_1405BDF30* std::vector<Component_1405BDF30>::_Emplace_reallocate<const Component_1405BDF30&>(Component_1405BDF30* const pWhere, const Component_1405BDF30& tValue);   // 0x00000001405C7DF0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1405BDF30 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1405BDF30> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1405BDF30& tComponent)
    {
        tInstances.push_back(tComponent);
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_14058FC90;
struct Registry_14058FC90
{
    Pool_14058FC90& Assure();   // 0x000000014058FC90
};

struct Entry_1405BDF30
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1405BDF30
{
    void* pUnk00;                           // 0x00
    Registry_14058FC90* pRegistry;          // 0x08
    Entry_1405BDF30* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405BDF30* End() const { return pEntries + nEntries; }
};

struct Span_1405BDF30
{
    Entry_1405BDF30* pData;
    unsigned long long nSize;
    Entry_1405BDF30* begin() const { return pData; }
    Entry_1405BDF30* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405BDF30* Circular(Entry_1405BDF30* pBegin, Entry_1405BDF30* pEnd, Entry_1405BDF30* pHint, int nKey, const Table_1405BDF30* pTable)
{
    Entry_1405BDF30* p = pHint;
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
struct Visit_1405BDF30
{
    Table_1405BDF30* pTable;                // 0x00
    Entry_1405BDF30** ppHint;               // 0x08

     void operator()(entt::entity nKey, const Component_1405BDF30& tComponent) const
    {
        Table_1405BDF30* p = pTable;
        const Span_1405BDF30& t = reinterpret_cast<const Span_1405BDF30&>(p->pEntries);
        Entry_1405BDF30* const pHint = *ppHint;
        Entry_1405BDF30* const pFirst = t.begin();
        Entry_1405BDF30* pEntry = Circular(pFirst, t.end(), pHint, (int)nKey, p);
        if (pEntry != t.end())
        {
            Registry_14058FC90* pRegistry = p->pRegistry;
            entt::entity nEntity = pEntry->nEntity;
            reinterpret_cast<Storage_1405BDF30&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
            *ppHint = pEntry;
        }
    }
};

// 0x00000001405BDF30
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1405BDF30>::each<Visit_1405BDF30>(Visit_1405BDF30) const;
