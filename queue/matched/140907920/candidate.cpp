// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Source_140907920 { unsigned char n00; };
struct First_140907920
{
    char a00[0x64];
    unsigned char n64;                         // 0x64
    char a65[3];
};
struct Second_140907920
{
    char a00[0xD0];
    unsigned char nD0;                         // 0xD0
    char aD1[7];
};
template<> template<> entt::storage_traits<entt::entity, Source_140907920>::storage_type* entt::basic_registry<entt::entity>::assure<Source_140907920>();   // 0x00000001405A5CD0
template<> template<> entt::storage_traits<entt::entity, First_140907920>::storage_type* entt::basic_registry<entt::entity>::assure<First_140907920>();   // 0x00000001405A5AC0
template<> template<> entt::storage_traits<entt::entity, Second_140907920>::storage_type* entt::basic_registry<entt::entity>::assure<Second_140907920>();   // 0x00000001405A8070

struct Entry_140907920
{
    int nKey;                                  // 0x00
    entt::entity nEntity;                      // 0x04
};
// Which entity of the target stands for which one of the source.
struct Table_140907920
{
    entt::registry* pSource;                   // 0x00
    entt::registry* pTarget;                   // 0x08
    Entry_140907920* pEntries;                 // 0x10
    unsigned long long nEntries;               // 0x18

    Entry_140907920* End() const { return pEntries + nEntries; }
};

// The same entries as a span of its own.
struct Span_140907920
{
    Entry_140907920* pData;
    unsigned long long nSize;
    Entry_140907920* begin() const { return pData; }
    Entry_140907920* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140907920* Circular(Entry_140907920* pBegin, Entry_140907920* pEnd, Entry_140907920* pHint, int nKey, const Table_140907920* pTable)
{
    Entry_140907920* p = pHint;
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
// 0x0000000140907920
void sub_0000000140907920(Table_140907920* pTable)
{
    Entry_140907920* pHint = pTable->pEntries;
    for (const entt::entity nKey : pTable->pSource->view<Source_140907920>())
    {
        const Span_140907920& t = reinterpret_cast<const Span_140907920&>(pTable->pEntries);
        Entry_140907920* const pFirstEntry = t.begin();
        Entry_140907920* pEntry = Circular(pFirstEntry, t.end(), pHint, (int)nKey, pTable);
        if (pEntry != reinterpret_cast<const Span_140907920&>(pTable->pEntries).end())
        {
            const entt::entity nEntity = pEntry->nEntity;
            entt::registry* pTarget = pTable->pTarget;
            const Source_140907920& tSource = pTable->pSource->get<Source_140907920>(nKey);
            if (tSource.n00 != 0xFF)
            {
                if (First_140907920* pFirst = pTarget->try_get<First_140907920>(nEntity))
                    pFirst->n64 = tSource.n00;
                else if (Second_140907920* pSecond = pTarget->try_get<Second_140907920>(nEntity))
                    pSecond->nD0 = tSource.n00;
            }
            pHint = pEntry;
        }
    }
}
