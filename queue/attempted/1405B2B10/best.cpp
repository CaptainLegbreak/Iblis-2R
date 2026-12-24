// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }

class __declspec(novtable) RefCount_1405B2B10
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_1405B2B10* pRep;               // 0x08
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct Handle_14090FB40 : SharedPtr_140097000
{
    Handle_14090FB40() { pObject = nullptr; pRep = nullptr; }
    Handle_14090FB40(Handle_14090FB40&& tOther) { pObject = tOther.pObject; pRep = tOther.pRep; tOther.pObject = nullptr; tOther.pRep = nullptr; }
    Handle_14090FB40& operator=(Handle_14090FB40&& tOther)
    {
        sub_0000000140097000(this, &tOther);
        return *this;
    }
    ~Handle_14090FB40()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_140559CD0
{
    Handle_14090FB40 sub_0000000140559CD0(unsigned long long nId, bool bFilter);   // 0x0000000140559CD0
};
struct Context_140544FD0
{
    char unk0x00[0x20];
    Owner_140559CD0* pView;                 // 0x20
};
Context_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0

struct Object_1405B2B10
{
    char a00[0xD8];
    unsigned long long nId;                 // 0xD8
};
struct First_1405B2B10
{
    int a00[0x68];
};
struct Second_1405B2B10
{
    int a00[0xCA];
};
struct Third_1405B2B10
{
    void* p00;                              // 0x00
    Object_1405B2B10* pObject;              // 0x08
};
struct Without_1405B2B10 {};
bool sub_0000000140600270(Second_1405B2B10& tSecond);   // 0x0000000140600270
void sub_000000014060E2D0(Object_1405B2B10* pObject, const Handle_14090FB40& tObject, First_1405B2B10& tFirst, int nUnused3, bool bUnused4);   // 0x000000014060E2D0

struct Visit_1405B2B10
{
    void operator()(const entt::entity nEntity, First_1405B2B10& tFirst, Second_1405B2B10& tSecond, Third_1405B2B10& tThird) const
    {
        if (!sub_0000000140600270(tSecond))
            return;
        Object_1405B2B10* pObject = tThird.pObject;
        Owner_140559CD0* pView = sub_0000000140544FD0()->pView;
        Handle_14090FB40 tObject;
        if (pObject)
            tObject = pView->sub_0000000140559CD0(pObject->nId, true);
        // non-original: the last two arguments stand for values that the original's calls don't show (7 and not 0
        // only keeps our compiler from putting a zero into a register for them)
        sub_000000014060E2D0(pObject, tObject, tFirst, 7, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has the three components and not the fourth, in the order of one pool.
// 0x00000001405B2B10
template void entt::basic_view<entt::entity, entt::exclude_t<Without_1405B2B10>, First_1405B2B10, Second_1405B2B10, Third_1405B2B10>::traverse<Second_1405B2B10, Visit_1405B2B10>(Visit_1405B2B10) const;
