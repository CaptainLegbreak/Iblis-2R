// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Source_140896300 { unsigned char n00; };
struct First_140896300
{
    char a00[0x64];
    unsigned char n64;                         // 0x64
    char a65[3];
};
struct Second_140896300
{
    char a00[0xD0];
    unsigned char nD0;                         // 0xD0
    char aD1[7];
};
template<> template<> entt::storage_traits<entt::entity, Source_140896300>::storage_type* entt::basic_registry<entt::entity>::assure<Source_140896300>();   // 0x00000001405373A0
template<> template<> entt::storage_traits<entt::entity, First_140896300>::storage_type* entt::basic_registry<entt::entity>::assure<First_140896300>();   // 0x0000000140537190
template<> template<> entt::storage_traits<entt::entity, Second_140896300>::storage_type* entt::basic_registry<entt::entity>::assure<Second_140896300>();   // 0x0000000140539740

struct Entry_140896300
{
    int nKey;                                  // 0x00
    entt::entity nEntity;                      // 0x04
};
// Which entity of the target stands for which one of the source.
struct Table_140896300
{
    entt::registry* pSource;                   // 0x00
    entt::registry* pTarget;                   // 0x08
    Entry_140896300* pEntries;                 // 0x10
    unsigned long long nEntries;               // 0x18

    Entry_140896300* End() const { return pEntries + nEntries; }
};

// The same entries as a span of its own.
struct Span_140896300
{
    Entry_140896300* pData;
    unsigned long long nSize;
    Entry_140896300* begin() const { return pData; }
    Entry_140896300* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140896300* Circular(Entry_140896300* pBegin, Entry_140896300* pEnd, Entry_140896300* pHint, int nKey, const Table_140896300* pTable)
{
    Entry_140896300* p = pHint;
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
// 0x0000000140896300
void sub_0000000140896300(Table_140896300* pTable)
{
    Entry_140896300* pHint = pTable->pEntries;
    for (const entt::entity nKey : pTable->pSource->view<Source_140896300>())
    {
        const Span_140896300& t = reinterpret_cast<const Span_140896300&>(pTable->pEntries);
        Entry_140896300* const pFirstEntry = t.begin();
        Entry_140896300* pEntry = Circular(pFirstEntry, t.end(), pHint, (int)nKey, pTable);
        if (pEntry != reinterpret_cast<const Span_140896300&>(pTable->pEntries).end())
        {
            const entt::entity nEntity = pEntry->nEntity;
            entt::registry* pTarget = pTable->pTarget;
            const Source_140896300& tSource = pTable->pSource->get<Source_140896300>(nKey);
            if (tSource.n00 != 0xFF)
            {
                if (First_140896300* pFirst = pTarget->try_get<First_140896300>(nEntity))
                    pFirst->n64 = tSource.n00;
                else if (Second_140896300* pSecond = pTarget->try_get<Second_140896300>(nEntity))
                    pSecond->nD0 = tSource.n00;
            }
            pHint = pEntry;
        }
    }
}
