// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#include <xmmintrin.h>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Block_140839390 { __m128 aRows[6]; };

// Six vectors, copied as one block by a copy constructor of its own.
struct Rows_140839390
{
    __m128 aRows[6];                        // 0x00

    Rows_140839390(const Rows_140839390& t) { *(Block_140839390*)this = *(const Block_140839390*)&t; }
};

struct Component_140839390
{
    Rows_140839390 tRows;                   // 0x00
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
template<> template<> __declspec(noalias) Component_140839390* std::vector<Component_140839390>::_Emplace_reallocate<Component_140839390>(Component_140839390* const pWhere, Component_140839390&& tValue);   // 0x00000001405B6BE0

struct Pool_1401B15C0;
struct Registry_1401B15C0
{
    Pool_1401B15C0& sub_000000014058DDA0();   // 0x000000014058DDA0

    typedef entt::storage_traits<entt::entity, Component_140839390>::storage_type Pool;
    Pool* Assure() { return reinterpret_cast<Pool*>(&sub_000000014058DDA0()); }
};

struct Entry_140839390
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_140839390
{
    void* pUnk00;                           // 0x00
    Registry_1401B15C0* pRegistry;          // 0x08
    Entry_140839390* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140839390* End() const { return pEntries + nEntries; }
};

struct Span_140839390
{
    Entry_140839390* pData;
    unsigned long long nSize;
    Entry_140839390* begin() const { return pData; }
    Entry_140839390* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140839390* Circular(Entry_140839390* pBegin, Entry_140839390* pEnd, Entry_140839390* pHint, int nKey, const Table_140839390* pTable)
{
    Entry_140839390* p = pHint;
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
struct Visit_140839390
{
    Table_140839390* pTable;                // 0x00
    Entry_140839390** ppHint;               // 0x08

    void operator()(int nKey, const Component_140839390& tComponent) const;
    void Visit(int nKey, const Component_140839390& tComponent) const;
};

// Gives the component to the entity the key stands for, unless the entity has one already.
// 0x0000000140839390
void Visit_140839390::Visit(int nKey, const Component_140839390& tComponent) const
{
    // non-original: a one-member struct decides the registers
    struct { Table_140839390* v; } tHeld;
    tHeld.v = pTable;
    Table_140839390*& p = tHeld.v;
    const Span_140839390& t = reinterpret_cast<const Span_140839390&>(p->pEntries);
    Entry_140839390* const pHint = *ppHint;
    Entry_140839390* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        Registry_1401B15C0* pRegistry = p->pRegistry;
        entt::entity nEntity = pEntry->nEntity;
        Registry_1401B15C0::Pool* pPool = pRegistry->Assure();
        if (!pPool->contains(nEntity))
            pPool->emplace(reinterpret_cast<entt::registry&>(*pRegistry), nEntity, tComponent);
        *ppHint = pEntry;
    }
}
