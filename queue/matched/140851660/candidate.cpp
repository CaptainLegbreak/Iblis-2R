// Gives a component to the entity its key stands for, for each one the visitor is called with.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Vec3_1408288B0 { float x, y, z; };
struct Vec4_1408288B0 { float x, y, z, w; };
// a value that may be missing
struct OptionalVec4_1408288B0
{
    union
    {
        char cEmpty;
        Vec4_1408288B0 tValue;       // 0x00
    };
    bool bHasValue;                  // 0x10

    OptionalVec4_1408288B0() : bHasValue(false) {}
    OptionalVec4_1408288B0(const OptionalVec4_1408288B0& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    OptionalVec4_1408288B0(OptionalVec4_1408288B0&& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    ~OptionalVec4_1408288B0() { bHasValue = false; }
    OptionalVec4_1408288B0& operator=(OptionalVec4_1408288B0&& o)
    {
        bHasValue = o.bHasValue;
        if (bHasValue)
            tValue = o.tValue;
        return *this;
    }
};
struct alignas(16) Component_1408288B0
{
    float fField00 = 0.0f;           // 0x00
    Vec3_1408288B0 tField04 = {};    // 0x04
    OptionalVec4_1408288B0 tField10; // 0x10
};

template<> template<> __declspec(noalias) Component_1408288B0* std::vector<Component_1408288B0>::_Emplace_reallocate<Component_1408288B0>(Component_1408288B0* const pWhere, Component_1408288B0&& tValue);   // 0x0000000140852920
template<> template<> entt::storage_traits<entt::entity, Component_1408288B0>::storage_type* entt::basic_registry<entt::entity>::assure<Component_1408288B0>();   // 0x00000001404CD370
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

struct Entry_140851660
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140851660
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_140851660* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140851660* End() const { return pEntries + nEntries; }
};

struct Span_140851660
{
    Entry_140851660* pData;
    unsigned long long nSize;
    Entry_140851660* begin() const { return pData; }
    Entry_140851660* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140851660* Circular(Entry_140851660* pBegin, Entry_140851660* pEnd, Entry_140851660* pHint, int nKey, const Table_140851660* pTable)
{
    Entry_140851660* p = pHint;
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
struct Argument_140851660
{
    const Component_1408288B0* pComponent;  // 0x00
    int nKey;                               // 0x08
};
struct Visit_140851660
{
    Table_140851660* pTable;                // 0x00
    Entry_140851660** ppHint;               // 0x08

    void Visit(const Argument_140851660& tArgument) const;
};

// Gives the component to the entity the key stands for.
// 0x0000000140851660
void Visit_140851660::Visit(const Argument_140851660& tArgument) const
{
    Table_140851660* p = pTable;
    const Component_1408288B0& tComponent = *tArgument.pComponent;
    const int nKey = tArgument.nKey;
    const Span_140851660& t = reinterpret_cast<const Span_140851660&>(p->pEntries);
    Entry_140851660* const pHint = *ppHint;
    Entry_140851660* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        entt::registry* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        pRegistry->emplace<Component_1408288B0>(nEntity, tComponent);
        *ppHint = pEntry;
    }
}
