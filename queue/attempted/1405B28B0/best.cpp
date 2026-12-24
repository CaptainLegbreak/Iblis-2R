// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

class __declspec(novtable) RefCount_1405B28B0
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
    RefCount_1405B28B0* pRep;               // 0x08
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct Handle_14090FB40 : SharedPtr_140097000
{
    Handle_14090FB40() { pObject = nullptr; pRep = nullptr; }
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

struct Object_1405B28B0
{
    char a00[0xD8];
    unsigned long long nId;                 // 0xD8
};
struct First_1405B28B0
{
    int a00[0x68];
};
struct Second_1405B28B0
{
    int a00[0xCA];
};
struct Third_1405B28B0
{
    void* p00;                              // 0x00
    Object_1405B28B0* pObject;              // 0x08
};
struct Without_1405B28B0 {};
bool sub_0000000140600270(Second_1405B28B0& tSecond);   // 0x0000000140600270
void sub_000000014060E2D0(Object_1405B28B0* pObject, const Handle_14090FB40& tObject, First_1405B28B0& tFirst);   // 0x000000014060E2D0

struct Visit_1405B28B0
{
    void operator()(First_1405B28B0& tFirst, Second_1405B28B0& tSecond, Third_1405B28B0& tThird) const
    {
        if (!sub_0000000140600270(tSecond))
            return;
        Object_1405B28B0* pObject = tThird.pObject;
        Owner_140559CD0* pView = sub_0000000140544FD0()->pView;
        Handle_14090FB40 tObject;
        if (pObject)
        {
            Handle_14090FB40 tFound = pView->sub_0000000140559CD0(pObject->nId, true);
            sub_0000000140097000(&tObject, &tFound);
        }
        sub_000000014060E2D0(pObject, tObject, tFirst);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has the three components and not the fourth, in the order of one pool.
// 0x00000001405B28B0
template void entt::basic_view<entt::entity, entt::exclude_t<Without_1405B28B0>, First_1405B28B0, Second_1405B28B0, Third_1405B28B0>::traverse<First_1405B28B0, Visit_1405B28B0>(Visit_1405B28B0) const;
