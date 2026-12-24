// iblis: std:c++17
// The body of a deferred task: starts a request of kind 2 for a named resource on the owner's service, handing it a weak
// reference to the owner, and keeps the request it gets back.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1400869B0
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    void DecrementWeaks()
    {
        long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }
    void DecrementUses()
    {
        if (((*(std::atomic<int>*)(&nUses))--) == 1)
        {
            Destroy();
            DecrementWeaks();
        }
    }
};
struct SharedPtr_1400869B0
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    ~SharedPtr_1400869B0()
    {
        if (pRep)
            pRep->DecrementUses();
    }
};
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0

inline void Assign_1(SharedPtr_1400869B0* p, SharedPtr_1400869B0&& t) { sub_00000001400869B0(p, &t); }
struct WeakPtr_1412F6920
{
    void* pObject;                          // 0x00
    RefCount_1400869B0* pRep;               // 0x08

    WeakPtr_1412F6920(const WeakPtr_1412F6920& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            ((std::atomic<int>*)&pRep->nWeaks)->fetch_add(1);
    }
    ~WeakPtr_1412F6920();
};
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct String_1412F6920
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1412F6920()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    ~String_1412F6920();
};
struct Text_1412F6920
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Request_1412F6920
{
    int nKind;                              // 0x00
    String_1412F6920 sName;                 // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34

    Request_1412F6920(int nKind_, const Text_1412F6920& tName) : nKind(nKind_), n30(0), n34(0)
    {
        sub_00000001400648B0(&sName, tName.pData, tName.nSize);
        n34 = 0;
    }
    Request_1412F6920(const Request_1412F6920&);
};
struct Service_1412F6920
{
    virtual SharedPtr_1400869B0 Start(Request_1412F6920 tRequest, WeakPtr_1412F6920 tOwner);
};
struct Owner_1412F6920
{
    char unk0x000[0x30];
    Service_1412F6920* pService;            // 0x30
    char unk0x038[0x258 - 0x38];
    WeakPtr_1412F6920 tSelf;                // 0x258
};
struct Task_1412F6920
{
    void* pVtbl;                            // 0x00
    SharedPtr_1400869B0* pResult;           // 0x08
    Owner_1412F6920* pOwner;                // 0x10
    const Text_1412F6920* pName;            // 0x18
};

// 0x00000001412F6920
void sub_00000001412F6920(Task_1412F6920* pThis)
{
    Assign_1(pThis->pResult, pThis->pOwner->pService->Start(Request_1412F6920(2, *pThis->pName), pThis->pOwner->tSelf));
}
