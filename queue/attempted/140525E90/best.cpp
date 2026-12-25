// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

class __declspec(novtable) RefCount_140525E90
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            const int nLeft = _InterlockedExchangeAdd(&nWeaks, -1); if (nLeft - 1 == 0) 
                DeleteThis();
        }
    }
};
struct SharedPtr_140525E90
{
    void* pObject;                          // 0x00
    RefCount_140525E90* pRep;               // 0x08

    SharedPtr_140525E90(SharedPtr_140525E90&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    __forceinline ~SharedPtr_140525E90() { if (pRep) { if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1) { RefCount_140525E90* const p = pRep; p->Destroy(); const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1); if (nLeft - 1 == 0) p->DeleteThis(); } } }
};
struct First_140525E90
{
    int a00[0xC];
};
struct Second_140525E90
{
    int a00[0x50];
};
struct Visit_140525E90
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    SharedPtr_140525E90 tObject;            // 0x10

    __forceinline Visit_140525E90(Visit_140525E90&& tOther) : p00(tOther.p00), p08(tOther.p08), tObject(static_cast<SharedPtr_140525E90&&>(tOther.tObject)) {}
    __forceinline ~Visit_140525E90() {}

    void operator()(First_140525E90& tFirst, Second_140525E90& tSecond) const
    {
        // non-original: 0 stands for the second argument, whose value the original's calls don't show
        Visit(0, tFirst, tSecond);
    }
    __declspec(noalias) void Visit(int nUnused, First_140525E90& tFirst, Second_140525E90& tSecond) const;   // 0x000000014053FC50
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has both components.
// 0x0000000140525E90
template void entt::basic_view<entt::entity, entt::exclude_t<>, First_140525E90, Second_140525E90>::each(Visit_140525E90) const;
