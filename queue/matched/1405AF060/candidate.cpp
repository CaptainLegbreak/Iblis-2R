// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

namespace entt { enum class entity : std::uint32_t; }

struct SharedObject
{
    virtual void Destroy(int nFlags);

    char pad08[0x20];
    short volatile nRefs;                   // 0x28
    unsigned char volatile nState;          // 0x2A
};
struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;               // 0x1A8
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80

// The pointer as it is passed on: the callee drops the reference.
struct RawRef_14066B210
{
    SharedObject* pObject;
};
void sub_00000001405AD340(Pools* pPools, RawRef_14066B210& tObject);   // 0x00000001405AD340

// Intrusive pointer with a 16-bit count.
struct SharedRef_1405AF060
{
    SharedObject* pShared;                  // 0x00

    __forceinline void Reset()
    {
        SharedObject* const pOld = pShared;
        if (pOld != nullptr && _InterlockedExchangeAdd16(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pOld);
        }
        pShared = nullptr;
    }
};

struct First_1405AF060
{
    char a00[0xB8];
    void* pB8;                              // 0xB8
    char aC0[8];
    SharedRef_1405AF060 tObject;          // 0xC8
};
struct Without0_1405AF060 {};
struct Without1_1405AF060 {};

struct Visit_1405AF060
{
    void operator()(First_1405AF060& tFirst) const
    {
        if (tFirst.pB8 != nullptr && tFirst.tObject.pShared != nullptr)
        {
            if (tFirst.tObject.pShared->nState != 0)
            {
                Pools* const pPools = sub_0000000140750C80();
                RawRef_14066B210 tObject = { tFirst.tObject.pShared };
                if (tObject.pObject != nullptr)
                    _InterlockedExchangeAdd16(&tObject.pObject->nRefs, 1);
                sub_00000001405AD340(pPools, tObject);
            }
            tFirst.tObject.Reset();
        }
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Waits for the shared object of every entity that has the component, then drops the reference and clears the pointer.
// 0x00000001405AF060
template void entt::basic_view<entt::entity, entt::exclude_t<Without0_1405AF060, Without1_1405AF060>, First_1405AF060>::traverse<First_1405AF060, Visit_1405AF060>(Visit_1405AF060) const;
