#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
    ~SharedRef_00000001405A5060()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);             // 0x00000001405AD780
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pResult, const char* szName);   // 0x00000001407737E0

// A reference made from a name.
struct NameRef_00000001405A4F80
{
    Shared_00000001405A5060* pShared;
    NameRef_00000001405A4F80(const char* szName);
};

// Makes the reference from a name: empty for a null or empty name, otherwise the object 0x1407737E0 finds for it.
// 0x00000001405A4F80
NameRef_00000001405A4F80::NameRef_00000001405A4F80(const char* szName)
{
    pShared = nullptr;
    if (szName && *szName)
    {
        SharedRef_00000001405A5060 tFound;
        SharedRef_00000001405A5060* pFound = ((SharedRef_00000001405A5060*)sub_00000001407737E0((String_1407737E0*)&tFound, szName));
        Shared_00000001405A5060* pOld = pShared;
        pShared = pFound->pShared;
        pFound->pShared = pOld;
        sub_00000001405AD780(pFound, nullptr);
    }
}
