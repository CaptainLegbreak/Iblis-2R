// iblis: std:c++17
// The body of a deferred task: starts a request of kind 2 for a named resource on the owner's service, handing it a weak
// reference to the owner, and keeps the request it gets back.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140097000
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
struct SharedPtr_140097000
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    ~SharedPtr_140097000()
    {
        if (pRep)
            pRep->DecrementUses();
    }
};
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000

inline void Assign_1(SharedPtr_140097000* p, SharedPtr_140097000&& t) { sub_0000000140097000(p, &t); }
struct WeakPtr_1413850F0
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    WeakPtr_1413850F0(const WeakPtr_1413850F0& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        if (pRep)
            ((std::atomic<int>*)&pRep->nWeaks)->fetch_add(1);
    }
    ~WeakPtr_1413850F0();
};
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct String_1413850F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1413850F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    ~String_1413850F0();
};
struct Text_1413850F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
struct Request_1413850F0
{
    int nKind;                              // 0x00
    String_1413850F0 sName;                 // 0x08
    int n30;                                // 0x30
    short n34;                              // 0x34

    Request_1413850F0(int nKind_, const Text_1413850F0& tName) : nKind(nKind_), n30(0), n34(0)
    {
        sub_0000000140069E00(&sName, tName.pData, tName.nSize);
        n34 = 0;
    }
    Request_1413850F0(const Request_1413850F0&);
};
struct Service_1413850F0
{
    virtual SharedPtr_140097000 Start(Request_1413850F0 tRequest, WeakPtr_1413850F0 tOwner);
};
struct Owner_1413850F0
{
    char unk0x000[0x30];
    Service_1413850F0* pService;            // 0x30
    char unk0x038[0x258 - 0x38];
    WeakPtr_1413850F0 tSelf;                // 0x258
};
struct Task_1413850F0
{
    void* pVtbl;                            // 0x00
    SharedPtr_140097000* pResult;           // 0x08
    Owner_1413850F0* pOwner;                // 0x10
    const Text_1413850F0* pName;            // 0x18
};

// 0x00000001413850F0
void sub_00000001413850F0(Task_1413850F0* pThis)
{
    Assign_1(pThis->pResult, pThis->pOwner->pService->Start(Request_1413850F0(2, *pThis->pName), pThis->pOwner->tSelf));
}
