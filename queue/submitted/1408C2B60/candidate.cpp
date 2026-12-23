// Gives a component to the entity its key stands for, for each one the visitor is called with.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Vec3_140899CB0 { float x, y, z; };
struct Vec4_140899CB0 { float x, y, z, w; };
// a value that may be missing
struct OptionalVec4_140899CB0
{
    union
    {
        char cEmpty;
        Vec4_140899CB0 tValue;       // 0x00
    };
    bool bHasValue;                  // 0x10

    OptionalVec4_140899CB0() : bHasValue(false) {}
    OptionalVec4_140899CB0(const OptionalVec4_140899CB0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    OptionalVec4_140899CB0(OptionalVec4_140899CB0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    ~OptionalVec4_140899CB0() { bHasValue = false; }
    OptionalVec4_140899CB0& operator=(OptionalVec4_140899CB0&& o)
    {
        bHasValue = o.bHasValue;
        if (bHasValue)
            tValue = o.tValue;
        return *this;
    }
};
struct alignas(16) Component_140899CB0
{
    float fField00 = 0.0f;           // 0x00
    Vec3_140899CB0 tField04 = {};    // 0x04
    OptionalVec4_140899CB0 tField10; // 0x10
};

template<> template<> __declspec(noalias) Component_140899CB0* std::vector<Component_140899CB0>::_Emplace_reallocate<Component_140899CB0>(Component_140899CB0* const pWhere, Component_140899CB0&& tValue);   // 0x00000001408C3E20
template<> template<> entt::storage_traits<entt::entity, Component_140899CB0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_140899CB0>();   // 0x000000014053BC10
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

struct Entry_1408C2B60
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1408C2B60
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_1408C2B60* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408C2B60* End() const { return pEntries + nEntries; }
};

struct Span_1408C2B60
{
    Entry_1408C2B60* pData;
    unsigned long long nSize;
    Entry_1408C2B60* begin() const { return pData; }
    Entry_1408C2B60* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408C2B60* Circular(Entry_1408C2B60* pBegin, Entry_1408C2B60* pEnd, Entry_1408C2B60* pHint, int nKey, const Table_1408C2B60* pTable)
{
    Entry_1408C2B60* p = pHint;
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
struct Argument_1408C2B60
{
    const Component_140899CB0* pComponent;  // 0x00
    int nKey;                               // 0x08
};
struct Visit_1408C2B60
{
    Table_1408C2B60* pTable;                // 0x00
    Entry_1408C2B60** ppHint;               // 0x08

    void Visit(const Argument_1408C2B60& tArgument) const;
};

// Gives the component to the entity the key stands for.
// 0x00000001408C2B60
void Visit_1408C2B60::Visit(const Argument_1408C2B60& tArgument) const
{
    Table_1408C2B60* p = pTable;
    const Component_140899CB0& tComponent = *tArgument.pComponent;
    const int nKey = tArgument.nKey;
    const Span_1408C2B60& t = reinterpret_cast<const Span_1408C2B60&>(p->pEntries);
    Entry_1408C2B60* const pHint = *ppHint;
    Entry_1408C2B60* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        entt::registry* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        pRegistry->emplace<Component_140899CB0>(nEntity, tComponent);
        *ppHint = pEntry;
    }
}
