#include <atomic>
#include <intrin.h>

struct RefCount_1413A3470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                     // 0x10
    virtual void DeleteThis();                  // 0x18
    std::atomic<int> nUses;                        // 0x08
    std::atomic<int> nWeaks;                       // 0x0C

    bool IncrefNz()
    {
        long nCount = *reinterpret_cast<volatile long*>(&nUses);
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&nUses), nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Decwref()
    {
        int nWeaksLeft = nWeaks.fetch_sub(1);
        if (nWeaksLeft - 1 == 0)
            DeleteThis();
    }
    void Decref()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};

struct Session_1408FA230;

// A strong reference: the object and its counts.
struct Shared_1408FA230
{
    void* pObject;
    RefCount_1413A3470* pRep;

    // Locks another reference: shares its object when that object is still alive.
    Shared_1408FA230(const Shared_1408FA230& tOther, int)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    ~Shared_1408FA230()
    {
        if (pRep)
            pRep->Decref();
    }
    void Reset()
    {
        RefCount_1413A3470* pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld)
            pOld->Decref();
    }
};

void sub_0000000140955D40(Session_1408FA230* pSession, Shared_1408FA230 tOwner);   // 0x0000000140955D40

struct Client_1408FA230
{
    char pad00[0x10];
    Shared_1408FA230 tOwner;                // 0x10
    Session_1408FA230* pSession;            // 0x20
    RefCount_1413A3470* pSessionRep;        // 0x28
};

// Hands the session a strong reference to the owner (when it is still alive), then drops the owner and the session.
// 0x00000001408FA230
void sub_00000001408FA230(Client_1408FA230* pThis)
{
    Session_1408FA230* pSession = pThis->pSession;
    if (!pSession)
        return;
    sub_0000000140955D40(pSession, Shared_1408FA230(pThis->tOwner, 0));
    pThis->tOwner.Reset();
    RefCount_1413A3470* pOld = pThis->pSessionRep;
    pThis->pSession = nullptr;
    pThis->pSessionRep = nullptr;
    if (pOld)
        pOld->Decref();
}
