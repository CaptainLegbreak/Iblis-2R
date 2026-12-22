#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);             // 0x000000014061D0E0
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pResult, const char* szName);   // 0x00000001407E4900

// A reference made from a name.
struct NameRef_0000000140613F70
{
    Shared_0000000140614050* pShared;
    NameRef_0000000140613F70(const char* szName);
};

// Makes the reference from a name: empty for a null or empty name, otherwise the object 0x1407E4900 finds for it.
// 0x0000000140613F70
NameRef_0000000140613F70::NameRef_0000000140613F70(const char* szName)
{
    pShared = nullptr;
    if (szName && *szName)
    {
        SharedRef_0000000140614050 tFound;
        SharedRef_0000000140614050* pFound = ((SharedRef_0000000140614050*)sub_00000001407E4900((String_1407E4900*)&tFound, szName));
        Shared_0000000140614050* pOld = pShared;
        pShared = pFound->pShared;
        pFound->pShared = pOld;
        sub_000000014061D0E0(pFound, nullptr);
    }
}
