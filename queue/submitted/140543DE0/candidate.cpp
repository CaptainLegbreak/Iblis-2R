// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>

class __declspec(novtable) RefCount_140543DE0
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
    RefCount_140543DE0* pRep;               // 0x08
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Handle_14089E520 : SharedPtr_1400869B0
{
    Handle_14089E520() { pObject = nullptr; pRep = nullptr; }
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter, void* pUnused4);   // 0x00000001404EB430
// iblis: differs a member that returns the handle by value; written out so that the argument it never reads can be counted
// The handle that the look-up by id gives, written by the callee.
struct Found_140543DE0 : SharedPtr_1400869B0 { Found_140543DE0() {} ~Found_140543DE0() { if (pRep) pRep->Release(); } };
struct Context_1404D6780
{
    char unk0x00[0x20];
    Owner_1404EB430* pView;                 // 0x20
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780

struct Object_140544040
{
    char a00[0xD8];
    unsigned long long nId;                 // 0xD8
};
struct First_140544040
{
    int a00[0x68];
};
struct Second_140544040
{
    int a00[0xCA];
};
struct Third_140543DE0
{
    void* p00;                              // 0x00
    Object_140544040* pObject;              // 0x08
};
struct Without_140543DE0 {};
bool sub_00000001405913D0(Second_140544040& tSecond);   // 0x00000001405913D0
void sub_000000014059F2F0(Object_140544040* pObject, const Handle_14089E520& tObject, First_140544040& tFirst, int nUnused3, bool bUnused4);   // 0x000000014059F2F0

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"
struct Visit_140543DE0
{
    void operator()(const entt::entity nEntity, First_140544040& tFirst, Second_140544040& tSecond, Third_140543DE0& tThird) const
    {
        if (!sub_00000001405913D0(tSecond))
            return;
        Object_140544040* pObject = tThird.pObject;
        Owner_1404EB430* pView = sub_00000001404D6780()->pView;
        Handle_14089E520 tObject;
        if (pObject)
        {
            Found_140543DE0 tFound;
            sub_00000001400869B0(&tObject, sub_00000001404EB430(pView, (Handle_14089E520*)&tFound, pObject->nId, true, nullptr));
        }
        // non-original: the last two arguments are unknown; the original's calls don't show them
        sub_000000014059F2F0(pObject, tObject, tFirst, 0, false);
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has the three components and not the fourth, in the order of one pool.
// 0x0000000140543DE0
template void entt::basic_view<entt::entity, entt::exclude_t<Without_140543DE0>, First_140544040, Second_140544040, Third_140543DE0>::traverse<First_140544040, Visit_140543DE0>(Visit_140543DE0) const;
