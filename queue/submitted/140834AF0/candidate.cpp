// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Source_140834AF0
{
    unsigned char n00;
    unsigned char n01;
};
struct First_140834AF0
{
    char a00[0x0E];
    unsigned char n0E;                         // 0x0E
    unsigned char n0F;                         // 0x0F
    char a10[0x10];
};
struct Second_140834AF0
{
    char a00[0xAA];
    unsigned char nAA;                         // 0xAA
    unsigned char nAB;                         // 0xAB
    char aAC[8];
};
template<> template<> entt::storage_traits<entt::entity, Source_140834AF0>::storage_type* entt::basic_registry<entt::entity>::assure<Source_140834AF0>();   // 0x00000001405A6540
template<> template<> entt::storage_traits<entt::entity, First_140834AF0>::storage_type* entt::basic_registry<entt::entity>::assure<First_140834AF0>();   // 0x00000001405A6990
template<> template<> entt::storage_traits<entt::entity, Second_140834AF0>::storage_type* entt::basic_registry<entt::entity>::assure<Second_140834AF0>();   // 0x00000001405A6780

struct Component_14055C660;
struct Registry_14053B080;
enum class Entity : unsigned int;
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
struct Handle_140904830
{
    void Update(unsigned int nEntity, unsigned char nA, unsigned char nB);   // 0x0000000140904830
};

struct Unused_140834AF0 { void* p; };
struct Entry_140834AF0
{
    int nKey;                                  // 0x00
    entt::entity nEntity;                      // 0x04
};
// Which entity of the target stands for which one of the source.
struct Table_140834AF0
{
    entt::registry* pSource;                   // 0x00
    entt::registry* pTarget;                   // 0x08
    Entry_140834AF0* pEntries;                 // 0x10
    unsigned long long nEntries;               // 0x18

    Entry_140834AF0* End() const { return pEntries + nEntries; }
};

// The same entries as a span of its own.
struct Span_140834AF0
{
    Entry_140834AF0* pData;
    unsigned long long nSize;
    Entry_140834AF0* begin() const { return pData; }
    Entry_140834AF0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140834AF0* Circular(Entry_140834AF0* pBegin, Entry_140834AF0* pEnd, Entry_140834AF0* pHint, int nKey, const Table_140834AF0* pTable)
{
    Entry_140834AF0* p = pHint;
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

// Hands the source's values on to the entities that stand for them in the target.
// 0x0000000140834AF0
void sub_0000000140834AF0(Table_140834AF0* pTable, Unused_140834AF0 tUnused)
{
    // The second argument is kept in its home slot and never read; what it is isn't known.
    Unused_140834AF0 tCopy = tUnused;
    (void)tCopy;
    Entry_140834AF0* pHint = pTable->pEntries;
    for (const entt::entity nKey : pTable->pSource->view<Source_140834AF0>())
    {
        const Span_140834AF0& t = reinterpret_cast<const Span_140834AF0&>(pTable->pEntries);
        Entry_140834AF0* const pFirstEntry = t.begin();
        Entry_140834AF0* pEntry = Circular(pFirstEntry, t.end(), pHint, (int)nKey, pTable);
        if (pEntry != reinterpret_cast<const Span_140834AF0&>(pTable->pEntries).end())
        {
            const entt::entity nEntity = pEntry->nEntity;
            entt::registry* pTarget = pTable->pTarget;
            const Source_140834AF0& tSource = pTable->pSource->get<Source_140834AF0>(nKey);
            if (First_140834AF0* pFirst = pTarget->try_get<First_140834AF0>(nEntity))
            {
                pFirst->n0E = tSource.n00;
                pFirst->n0F = tSource.n01;
            }
            else if (Second_140834AF0* pSecond = pTarget->try_get<Second_140834AF0>(nEntity))
            {
                pSecond->nAA = tSource.n00;
                pSecond->nAB = tSource.n01;
            }
            else if (Component_14055C660* pThird = sub_000000014055C660((Registry_14053B080*)pTarget, (Entity)nEntity))
            {
                reinterpret_cast<Handle_140904830*>(pThird)->Update((unsigned int)nEntity, tSource.n00, tSource.n01);
            }
            pHint = pEntry;
        }
    }
}
