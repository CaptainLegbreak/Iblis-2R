// iblis: std:c++17
// Appends every entity of an EnTT 3.6 (MIT) view of one component to an array.
#include <intrin.h>
#include <cstdint>
#include <new>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Component_14083FEF0
{
    int nUnused;
};

struct Array_14009C760;
void sub_000000014009C760(Array_14009C760* pThis, unsigned long long nRequired);   // 0x000000014009C760

struct Array_14083FEF0
{
    entt::entity* pData;                        // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(const entt::entity& nValue)
    {
        const unsigned long long nIndex = &nValue - pData;
        if (nCount == nCapacity)
            sub_000000014009C760(reinterpret_cast<Array_14009C760*>(this), nCapacity + 1);
        entt::entity* pWhere = pData + nCount;
        if (nIndex < nCount)
            new (pWhere) entt::entity(pData[nIndex]);
        else
            new (pWhere) entt::entity(nValue);
        ++nCount;
    }
};

typedef entt::basic_view<entt::entity, entt::exclude_t<>, const Component_14083FEF0> View_14083FEF0;

// 0x000000014083FEF0
void sub_000000014083FEF0(const View_14083FEF0& tView, Array_14083FEF0* pArray)
{
    for (auto t : tView.each())
    {
        const entt::entity nEntity = std::get<0>(t);
        pArray->PushBack(nEntity);
    }
}
