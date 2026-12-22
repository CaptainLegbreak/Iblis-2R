// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <atomic>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct RefCount_1406F9C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C
};

struct Weak_1406F9C50
{
    void* p;                                // 0x00
    RefCount_1406F9C50* pRep;               // 0x08

    Weak_1406F9C50(const Weak_1406F9C50& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep)
            pRep->nWeaks.fetch_add(1);
    }
    ~Weak_1406F9C50()
    {
        if (pRep && pRep->nWeaks.fetch_sub(1) == 1)
            pRep->DeleteThis();
    }
};

struct Vector3_1406F9C50 { float x, y, z; };
struct Color_1406F9C50 { float r, g, b, a; };

struct Component_1406F9C50
{
    int nValue00;                           // 0x00
    Vector3_1406F9C50 tValue04;             // 0x04
    unsigned long long nValue10;            // 0x10
    unsigned long long nValue18;            // 0x18
    bool bValue20;                          // 0x20
    bool bValue21;                          // 0x21
    bool bValue22;                          // 0x22
    bool bValue23;                          // 0x23
    Color_1406F9C50 tValue24;               // 0x24
    int nValue34;                           // 0x34
    float fValue38;                         // 0x38
    float fValue3C;                         // 0x3C
    float fValue40;                         // 0x40
    Weak_1406F9C50 tObject;                 // 0x48
    int nValue58;                           // 0x58
};

template<> void std::vector<Component_1406F9C50>::push_back(Component_1406F9C50&& tValue);   // 0x00000001406FC910

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Storage_1406F9C50 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Component_1406F9C50> tInstances;            // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    void Emplace(entt::registry& tRegistry, const entt::entity nEntity, const Component_1406F9C50& tComponent)
    {
        tInstances.push_back(Component_1406F9C50(tComponent));
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
    }
};

struct Pool_140580220;
struct Registry_140580220
{
    Pool_140580220& Assure();   // 0x0000000140580220
};

struct Entry_1406F9C50
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1406F9C50
{
    void* pUnk00;                           // 0x00
    Registry_140580220* pRegistry;          // 0x08
    Entry_1406F9C50* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1406F9C50* End() const { return pEntries + nEntries; }
};

struct Span_1406F9C50
{
    Entry_1406F9C50* pData;
    unsigned long long nSize;
    Entry_1406F9C50* begin() const { return pData; }
    Entry_1406F9C50* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1406F9C50* Circular(Entry_1406F9C50* pBegin, Entry_1406F9C50* pEnd, Entry_1406F9C50* pHint, int nKey, const Table_1406F9C50* pTable)
{
    Entry_1406F9C50* p = pHint;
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
struct Visit_1406F9C50
{
    Table_1406F9C50* pTable;                // 0x00
    Entry_1406F9C50** ppHint;               // 0x08

    void Visit(int nKey, const Component_1406F9C50& tComponent) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001406F9C50
void Visit_1406F9C50::Visit(int nKey, const Component_1406F9C50& tComponent) const
{
    Table_1406F9C50* p = pTable;
    const Span_1406F9C50& t = reinterpret_cast<const Span_1406F9C50&>(p->pEntries);
    Entry_1406F9C50* const pHint = *ppHint;
    Entry_1406F9C50* const pFirst = t.begin();
    Entry_1406F9C50* pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_140580220* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        reinterpret_cast<Storage_1406F9C50&>(pRegistry->Assure()).Emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
