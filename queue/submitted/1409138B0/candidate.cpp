// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<>, Component>::each: calls the visitor for every entity of the pool.
#include <cstdint>
#include <vector>
#include <cstring>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Name_1409138B0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    __forceinline int Compare(const Name_1409138B0& t) const
    {
        const unsigned long long nShared = t.nLength < nLength ? t.nLength : nLength;
        if (nShared != 0)
        {
            const int n = memcmp(pText, t.pText, nShared);
            if (n != 0)
                return n;
        }
        return (int)nLength - (int)t.nLength;
    }
};

struct Component_1409138B0
{
    Name_1409138B0 tName;                    // 0x00
    char pad10[0x48];                       // 0x10
};

// A value on its way to a target.
struct Record_14052E920
{
    float fValue;                           // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    float fStart;                           // 0x0C
    float fTarget;                          // 0x10
    float fElapsed;                         // 0x14
    float fDuration;                        // 0x18

    __forceinline void Go(float fTo, float fTime)
    {
        if (fTo == fValue || (fTarget == fTo && fDuration == fTime))
            return;
        fStart = fValue;
        fTarget = fTo;
        fElapsed = 0.0f;
        fDuration = fTime;
    }
};
Record_14052E920* sub_000000014052E920(void* pSource, unsigned int nHandle);   // 0x000000014052E920

struct Item_1409138B0
{
    char pad00[0x20];
    Name_1409138B0 tName;                    // 0x20
    char pad30[0x48];
};
struct Items_1409138B0
{
    Item_1409138B0* pItems;                  // 0x00
    unsigned long long nItems;              // 0x08

    Item_1409138B0* begin() const { return pItems; }
    Item_1409138B0* end() const { return pItems + nItems; }
};

// Fades the entity out when its name is in the list, and in when it isn't.
struct Visit_1409138B0
{
    void* pRegistry;                        // 0x00
    const Items_1409138B0* pList;            // 0x08

    void operator()(entt::entity nEntity, const Component_1409138B0& tComponent) const
    {
        bool bMissing = true;
        Record_14052E920* const pFade = sub_000000014052E920(pRegistry, (unsigned int)nEntity);
        for (const Item_1409138B0& tItem : *pList)
        {
            if (tItem.tName.Compare(tComponent.tName) == 0)
            {
                pFade->Go(0.0f, 0.5f);
                bMissing = false;
            }
        }
        if (bMissing)
            pFade->Go(1.0f, 0.5f);
    }
};

// 0x00000001409138B0
template void entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1409138B0>::each<Visit_1409138B0>(Visit_1409138B0) const;
