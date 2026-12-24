// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct RefCount_14068A020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};

struct Weak_14068A020
{
    void* p;                                // 0x00
    RefCount_14068A020* pRep;               // 0x08

    Weak_14068A020(const Weak_14068A020& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    ~Weak_14068A020()
    {
        if (pRep && pRep->nWeaks.fetch_sub(1) == 1)
            pRep->DeleteThis();
    }
};

struct Vector3_14068A020 { float x, y, z; };
struct Color_14068A020 { float r, g, b, a; };

struct Component_14068A020
{
    int nValue00;                           // 0x00
    Vector3_14068A020 tValue04;             // 0x04
    unsigned long long nValue10;            // 0x10
    unsigned long long nValue18;            // 0x18
    bool bValue20;                          // 0x20
    bool bValue21;                          // 0x21
    bool bValue22;                          // 0x22
    bool bValue23;                          // 0x23
    Color_14068A020 tValue24;               // 0x24
    int nValue34;                           // 0x34
    float fValue38;                         // 0x38
    float fValue3C;                         // 0x3C
    float fValue40;                         // 0x40
    Weak_14068A020 tObject;                 // 0x48
    int nValue58;                           // 0x58
};

template<> void std::vector<Component_14068A020>::push_back(Component_14068A020&& tValue);   // 0x000000014068CCE0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_14068A020 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_14068A020> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_14068A020& tComponent)
    {
        tInstances.push_back(Component_14068A020(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140511810;
struct Registry_140511810
{
    Pool_140511810& Assure();   // 0x0000000140511810
};

struct Entry_14068A020
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14068A020
{
    void* pUnk00;                           // 0x00
    Registry_140511810* pRegistry;          // 0x08
    Entry_14068A020* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14068A020* End() const { return pEntries + nEntries; }
};

struct Span_14068A020
{
    Entry_14068A020* pData;
    unsigned long long nSize;
    Entry_14068A020* begin() const { return pData; }
    Entry_14068A020* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14068A020* Circular(Entry_14068A020* pBegin, Entry_14068A020* pEnd, Entry_14068A020* pHint, int nKey, const Table_14068A020* pTable)
{
    Entry_14068A020* p = pHint;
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

// What each call of the visitor shares: the table, and where its last search ended.
struct Visit_14068A020
{
    Table_14068A020* pTable;                // 0x00
    Entry_14068A020** ppHint;               // 0x08

    void Visit(int nKey, const Component_14068A020& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x000000014068A020
void Visit_14068A020::Visit(int nKey, const Component_14068A020& tComponent) const
{
    Table_14068A020* p = pTable;
    const Span_14068A020& t = reinterpret_cast<const Span_14068A020&>(p->pEntries);
    Entry_14068A020* const pHint = *ppHint;
    Entry_14068A020* const pFirst = t.begin();
    Entry_14068A020* pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_140511810* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_14068A020&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
