// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <xmmintrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Block_1407C81D0 { __m128 aRows[6]; };

// Six vectors, copied as one block by a copy constructor of its own.
struct Rows_1407C81D0
{
    __m128 aRows[6];                        // 0x00

    Rows_1407C81D0(const Rows_1407C81D0& t) { *(Block_1407C81D0*)this = *(const Block_1407C81D0*)&t; }
};

struct Component_1407C81D0
{
    Rows_1407C81D0 tRows;                   // 0x00
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
template<> template<> __declspec(noalias) Component_1407C81D0* std::vector<Component_1407C81D0>::_Emplace_reallocate<Component_1407C81D0>(Component_1407C81D0* const pWhere, Component_1407C81D0&& tValue);   // 0x0000000140548110

struct Pool_140173C70;
struct Registry_140173C70
{
    Pool_140173C70& sub_000000014051F3D0();   // 0x000000014051F3D0

    typedef entt::storage_traits<entt::entity, Component_1407C81D0>::storage_type Pool;
    Pool* Assure() { return reinterpret_cast<Pool*>(&sub_000000014051F3D0()); }
};

struct Entry_1407C81D0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_1407C81D0
{
    void* pUnk00;                           // 0x00
    Registry_140173C70* pRegistry;          // 0x08
    Entry_1407C81D0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C81D0* End() const { return pEntries + nEntries; }
};

struct Span_1407C81D0
{
    Entry_1407C81D0* pData;
    unsigned long long nSize;
    Entry_1407C81D0* begin() const { return pData; }
    Entry_1407C81D0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C81D0* Circular(Entry_1407C81D0* pBegin, Entry_1407C81D0* pEnd, Entry_1407C81D0* pHint, int nKey, const Table_1407C81D0* pTable)
{
    Entry_1407C81D0* p = pHint;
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
struct Visit_1407C81D0
{
    Table_1407C81D0* pTable;                // 0x00
    Entry_1407C81D0** ppHint;               // 0x08

    void operator()(int nKey, const Component_1407C81D0& tComponent) const;
    void Visit(int nKey, const Component_1407C81D0& tComponent) const;
};

// Gives the component to the entity the key stands for, unless the entity has one already.
// 0x00000001407C81D0
void Visit_1407C81D0::Visit(int nKey, const Component_1407C81D0& tComponent) const
{
    // non-original: a one-member struct decides the registers
    struct { Table_1407C81D0* v; } tHeld;
    tHeld.v = pTable;
    Table_1407C81D0*& p = tHeld.v;
    const Span_1407C81D0& t = reinterpret_cast<const Span_1407C81D0&>(p->pEntries);
    Entry_1407C81D0* const pHint = *ppHint;
    Entry_1407C81D0* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_140173C70* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        Registry_140173C70::Pool* pPool = pRegistry->Assure();
        if (!pPool->contains(nEntity))
            pPool->emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
