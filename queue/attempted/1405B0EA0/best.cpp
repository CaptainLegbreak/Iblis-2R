// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

class RefCount_1405B0EA0
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* Slot0() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool AddUseIfAlive()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
struct Shared_1405B0EA0
{
    void* pObject;                          // 0x00
    RefCount_1405B0EA0* pRefCount;         // 0x08

    Shared_1405B0EA0() : pObject(nullptr), pRefCount(nullptr) {}
    Shared_1405B0EA0(const Shared_1405B0EA0&);
    ~Shared_1405B0EA0();
};
struct Weak_1405B0EA0
{
    void* pObject;                          // 0x00
    RefCount_1405B0EA0* pRefCount;         // 0x08

    // The object while it is still alive, else an empty pointer.
    __forceinline Shared_1405B0EA0 Lock() const
    {
        Shared_1405B0EA0 tResult;
        tResult.pRefCount = pRefCount;
        if (tResult.pRefCount)
        {
            if (tResult.pRefCount->AddUseIfAlive())
                tResult.pObject = pObject;
            else
                tResult.pRefCount = nullptr;
        }
        return tResult;
    }
};

namespace entt { enum class entity : std::uint32_t; }
struct C0_1405B0EA0 { int aData[148]; };
struct C1_1405B0EA0 { int aData[52]; };
struct C2_1405B0EA0 { int aData[148]; };
struct C3_1405B0EA0
{
    char unk00[0x48];
    Weak_1405B0EA0 tOwner;                 // 0x48
    char unk58[8];
};
struct X0_1405B0EA0 { int nUnused; };

void sub_00000001405FE9B0(C0_1405B0EA0& t0, entt::entity entity, Shared_1405B0EA0 tOwner, C1_1405B0EA0& t1, C2_1405B0EA0& t2);   // 0x00000001405FE9B0

struct Visit_1405B0EA0
{
    void* pUnused;

    void operator()(entt::entity entity, C0_1405B0EA0& t0, C1_1405B0EA0& t1, C2_1405B0EA0& t2, C3_1405B0EA0& t3) const
    {
        sub_00000001405FE9B0(t0, entity, t3.tOwner.Lock(), t1, t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x00000001405B0EA0
template void entt::basic_view<entt::entity, entt::exclude_t<X0_1405B0EA0>, C0_1405B0EA0, C1_1405B0EA0, C2_1405B0EA0, C3_1405B0EA0>::traverse<C3_1405B0EA0, Visit_1405B0EA0>(Visit_1405B0EA0) const;
