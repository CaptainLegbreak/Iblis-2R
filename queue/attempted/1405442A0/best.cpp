// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }

class __declspec(novtable) RefCount_1405442A0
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
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1405442A0* pRep;               // 0x08
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Handle_14089E520 : SharedPtr_1400869B0
{
    Handle_14089E520() { pObject = nullptr; pRep = nullptr; }
    Handle_14089E520(Handle_14089E520&& tOther) { pObject = tOther.pObject; pRep = tOther.pRep; tOther.pObject = nullptr; tOther.pRep = nullptr; }
    Handle_14089E520& operator=(Handle_14089E520&& tOther)
    {
        sub_00000001400869B0(this, &tOther);
        return *this;
    }
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430
{
    Handle_14089E520 sub_00000001404EB430(unsigned long long nId, bool bFilter);   // 0x00000001404EB430
};
struct Context_1404D6780
{
    char unk0x00[0x20];
    Owner_1404EB430* pView;                 // 0x20
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780

struct Object_1405442A0
{
    char a00[0xD8];
    unsigned long long nId;                 // 0xD8
};
struct First_1405442A0
{
    int a00[0x68];
};
struct Second_1405442A0
{
    int a00[0xCA];
};
struct Third_1405442A0
{
    void* p00;                              // 0x00
    Object_1405442A0* pObject;              // 0x08
};
struct Without_1405442A0 {};
bool sub_00000001405913D0(Second_1405442A0& tSecond);   // 0x00000001405913D0
void sub_000000014059F2F0(Object_1405442A0* pObject, const Handle_14089E520& tObject, First_1405442A0& tFirst, int nUnused3, bool bUnused4);   // 0x000000014059F2F0

struct Visit_1405442A0
{
    void operator()(const entt::entity nEntity, First_1405442A0& tFirst, Second_1405442A0& tSecond, Third_1405442A0& tThird) const
    {
        if (!sub_00000001405913D0(tSecond))
            return;
        Object_1405442A0* pObject = tThird.pObject;
        Owner_1404EB430* pView = sub_00000001404D6780()->pView;
        Handle_14089E520 tObject;
        if (pObject)
            tObject = pView->sub_00000001404EB430(pObject->nId, true);
        // non-original: the last two arguments stand for values that the original's calls don't show (7 and not 0
        // only keeps our compiler from putting a zero into a register for them)
        sub_000000014059F2F0(pObject, tObject, tFirst, 7, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has the three components and not the fourth, in the order of one pool.
// 0x00000001405442A0
template void entt::basic_view<entt::entity, entt::exclude_t<Without_1405442A0>, First_1405442A0, Second_1405442A0, Third_1405442A0>::traverse<Third_1405442A0, Visit_1405442A0>(Visit_1405442A0) const;
