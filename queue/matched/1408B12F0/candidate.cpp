// iblis: std:c++17
// Appends every entity of an EnTT 3.6 (MIT) view of one component to an array.
#include <intrin.h>
#include <cstdint>
#include <new>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_1408B12F0
{
    int nUnused;
};

struct Array_1400AD4E0;
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0

struct Array_1408B12F0
{
    entt::entity* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(const entt::entity& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nCount == nCapacity)
            sub_00000001400AD4E0(reinterpret_cast<Array_1400AD4E0*>(this), nCapacity + 1);
        entt::entity* pWhere = pData + nCount;
        if (nIndex < nCount)
            new (pWhere) entt::entity(pData[nIndex]);
        else
            new (pWhere) entt::entity(nValue);
        ++nCount;
    }
};

typedef entt::basic_view<entt::entity, entt::exclude_t<>, const Component_1408B12F0> View_1408B12F0;

// 0x00000001408B12F0
void sub_00000001408B12F0(const View_1408B12F0& tView, Array_1408B12F0* pArray)
{
    for (auto t : tView.each())
    {
        const entt::entity nEntity = std::get<0>(t);
        pArray->PushBack(nEntity);
    }
}
