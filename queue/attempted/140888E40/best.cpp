#include <atomic>
#include <intrin.h>

struct RefCount_141314730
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

struct Session_140888E40;

// A strong reference: the object and its counts.
struct Shared_140888E40
{
    void* pObject;
    RefCount_141314730* pRep;

    // Locks another reference: shares its object when that object is still alive.
    Shared_140888E40(const Shared_140888E40& tOther, int)
    {
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
    ~Shared_140888E40()
    {
        if (pRep)
            pRep->Decref();
    }
    void Reset()
    {
        RefCount_141314730* pOld = pRep;
        pObject = nullptr;
        pRep = nullptr;
        if (pOld)
            pOld->Decref();
    }
};

void sub_00000001408E3010(Session_140888E40* pSession, Shared_140888E40 tOwner);   // 0x00000001408E3010

struct Client_140888E40
{
    char pad00[0x10];
    Shared_140888E40 tOwner;                // 0x10
    Session_140888E40* pSession;            // 0x20
    RefCount_141314730* pSessionRep;        // 0x28
};

// Hands the session a strong reference to the owner (when it is still alive), then drops the owner and the session.
// 0x0000000140888E40
void sub_0000000140888E40(Client_140888E40* pThis)
{
    Session_140888E40* pSession = pThis->pSession;
    if (!pSession)
        return;
    sub_00000001408E3010(pSession, Shared_140888E40(pThis->tOwner, 0));
    pThis->tOwner.Reset();
    RefCount_141314730* pOld = pThis->pSessionRep;
    pThis->pSession = nullptr;
    pThis->pSessionRep = nullptr;
    if (pOld)
        pOld->Decref();
}
