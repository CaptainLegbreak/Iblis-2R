// iblis: std:c++17
// EnTT 3.6 (MIT) basic_view<Entity, exclude_t<...>, Component...>::traverse: visits the entities of one component's pool
// that have every other component and none of the excluded ones, and calls the functor with the entity and its components.
#include <intrin.h>
#include <cstdint>
#include <tuple>

class RefCount_140541D00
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
        long nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange(&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
};
struct Shared_140541D00
{
    void* pObject;                          // 0x00
    RefCount_140541D00* pRefCount;         // 0x08

    Shared_140541D00() : pObject(nullptr), pRefCount(nullptr) {}
    Shared_140541D00(const Shared_140541D00&);
    ~Shared_140541D00();
};
struct Weak_140541D00
{
    void* pObject;                          // 0x00
    RefCount_140541D00* pRefCount;         // 0x08

    // The object while it is still alive, else an empty pointer.
    __forceinline Shared_140541D00 Lock() const
    {
        Shared_140541D00 tResult;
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
struct C0_140541D00 { int aData[148]; };
struct C1_140541D00 { int aData[52]; };
struct C2_140541D00 { int aData[148]; };
struct C3_140541D00
{
    char unk00[0x48];
    Weak_140541D00 tOwner;                 // 0x48
    char unk58[8];
};
struct X0_140541D00 { int nUnused; };

void sub_000000014058FB10(C0_140541D00& t0, entt::entity entity, Shared_140541D00 tOwner, C1_140541D00& t1, C2_140541D00& t2);   // 0x000000014058FB10

struct Visit_140541D00
{
    void* pUnused;

    void operator()(entt::entity entity, C0_140541D00& t0, C1_140541D00& t1, C2_140541D00& t2, C3_140541D00& t3) const
    {
        sub_000000014058FB10(t0, entity, t3.tOwner.Lock(), t1, t2);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// 0x0000000140541D00
template void entt::basic_view<entt::entity, entt::exclude_t<X0_140541D00>, C0_140541D00, C1_140541D00, C2_140541D00, C3_140541D00>::traverse<C0_140541D00, Visit_140541D00>(Visit_140541D00) const;
