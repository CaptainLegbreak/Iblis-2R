// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Source_1407C39B0
{
    unsigned char n00;
    unsigned char n01;
};
struct First_1407C39B0
{
    char a00[0x0E];
    unsigned char n0E;                         // 0x0E
    unsigned char n0F;                         // 0x0F
    char a10[0x10];
};
struct Second_1407C39B0
{
    char a00[0xAA];
    unsigned char nAA;                         // 0xAA
    unsigned char nAB;                         // 0xAB
    char aAC[8];
};
template<> template<> entt::storage_traits<entt::entity, Source_1407C39B0>::storage_type* entt::basic_registry<entt::entity>::assure<Source_1407C39B0>();   // 0x0000000140537C10
template<> template<> entt::storage_traits<entt::entity, First_1407C39B0>::storage_type* entt::basic_registry<entt::entity>::assure<First_1407C39B0>();   // 0x0000000140538060
template<> template<> entt::storage_traits<entt::entity, Second_1407C39B0>::storage_type* entt::basic_registry<entt::entity>::assure<Second_1407C39B0>();   // 0x0000000140537E50

struct Component_1404EDD10;
struct Registry_1404CC7E0;
enum class Entity : unsigned int;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
struct Handle_140893290
{
    void Update(unsigned int nEntity, unsigned char nA, unsigned char nB);   // 0x0000000140893290
};

struct Unused_1407C39B0 { void* p; };
struct Entry_1407C39B0
{
    int nKey;                                  // 0x00
    entt::entity nEntity;                      // 0x04
};
// Which entity of the target stands for which one of the source.
struct Table_1407C39B0
{
    entt::registry* pSource;                   // 0x00
    entt::registry* pTarget;                   // 0x08
    Entry_1407C39B0* pEntries;                 // 0x10
    unsigned long long nEntries;               // 0x18

    Entry_1407C39B0* End() const { return pEntries + nEntries; }
};

// The same entries as a span of its own.
struct Span_1407C39B0
{
    Entry_1407C39B0* pData;
    unsigned long long nSize;
    Entry_1407C39B0* begin() const { return pData; }
    Entry_1407C39B0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C39B0* Circular(Entry_1407C39B0* pBegin, Entry_1407C39B0* pEnd, Entry_1407C39B0* pHint, int nKey, const Table_1407C39B0* pTable)
{
    Entry_1407C39B0* p = pHint;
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
// 0x00000001407C39B0
void sub_00000001407C39B0(Table_1407C39B0* pTable, Unused_1407C39B0 tUnused)
{
    // The second argument is kept in its home slot and never read; what it is isn't known.
    Unused_1407C39B0 tCopy = tUnused;
    (void)tCopy;
    Entry_1407C39B0* pHint = pTable->pEntries;
    for (const entt::entity nKey : pTable->pSource->view<Source_1407C39B0>())
    {
        const Span_1407C39B0& t = reinterpret_cast<const Span_1407C39B0&>(pTable->pEntries);
        Entry_1407C39B0* const pFirstEntry = t.begin();
        Entry_1407C39B0* pEntry = Circular(pFirstEntry, t.end(), pHint, (int)nKey, pTable);
        if (pEntry != reinterpret_cast<const Span_1407C39B0&>(pTable->pEntries).end())
        {
            const entt::entity nEntity = pEntry->nEntity;
            entt::registry* pTarget = pTable->pTarget;
            const Source_1407C39B0& tSource = pTable->pSource->get<Source_1407C39B0>(nKey);
            if (First_1407C39B0* pFirst = pTarget->try_get<First_1407C39B0>(nEntity))
            {
                pFirst->n0E = tSource.n00;
                pFirst->n0F = tSource.n01;
            }
            else if (Second_1407C39B0* pSecond = pTarget->try_get<Second_1407C39B0>(nEntity))
            {
                pSecond->nAA = tSource.n00;
                pSecond->nAB = tSource.n01;
            }
            else if (Component_1404EDD10* pThird = sub_00000001404EDD10((Registry_1404CC7E0*)pTarget, (Entity)nEntity))
            {
                reinterpret_cast<Handle_140893290*>(pThird)->Update((unsigned int)nEntity, tSource.n00, tSource.n01);
            }
            pHint = pEntry;
        }
    }
}
