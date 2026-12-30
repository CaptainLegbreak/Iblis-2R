// iblis: std:c++17
#include <atomic>
#include <intrin.h>

struct RefCount_1404C2D80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18

    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C

    bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange((long volatile*)&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Decref()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_add(-1) - 1 == 0)
                DeleteThis();
        }
    }
};

struct Weak_1404C2D80
{
    void* pObject;                          // 0x00
    RefCount_1404C2D80* pRep;               // 0x08
};

struct Shared_1404C2D80
{
    void* pObject;                          // 0x00
    RefCount_1404C2D80* pRep;               // 0x08

    Shared_1404C2D80() : pObject(nullptr), pRep(nullptr) {}
    ~Shared_1404C2D80()
    {
        if (pRep)
            pRep->Decref();
    }
    // Takes a reference while the object is alive; otherwise the object is null and the count stays.
    void Lock(const Weak_1404C2D80& tOther)
    {
        pRep = tOther.pRep;
        void* pObj = tOther.pObject;
        if (pRep && !pRep->IncrefNz())
            pObj = nullptr;
        pObject = pObj;
    }
};

// One of the players a request is waiting with, in an array sorted by key.
struct Element_1404C6040
{
    unsigned long long nKey;                // 0x00
    char pad_0008[8];
    Weak_1404C2D80 tHeld;                   // 0x10
    char pad_0020[0x20];
};

struct Vector_1404C6040
{
    Element_1404C6040* pData;               // 0x00
    unsigned long long nSize;               // 0x08

    Element_1404C6040* Erase(Element_1404C6040* pWhere);   // 0x00000001404C6040
};

// The first element whose key is not below nKey.
inline Element_1404C6040* LowerBound(Element_1404C6040* pFirst, Element_1404C6040* pLast, const unsigned long long& nKey)
{
    while (pFirst != pLast)
    {
        Element_1404C6040* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nKey < nKey)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// The element with this key, or the end.
inline Element_1404C6040* Find(Vector_1404C6040* pArray, const unsigned long long& nKey)
{
    Element_1404C6040* pEnd = pArray->pData + pArray->nSize;
    Element_1404C6040* pFirst = LowerBound(pArray->pData, pEnd, nKey);
    if (pFirst != pEnd)
        pFirst = !(nKey < pFirst->nKey) ? pFirst : pEnd;
    return pFirst;
}

struct Element_1404C4DB0
{
    unsigned long long nKey;                // 0x00
    Vector_1404C6040 tWaiting;              // 0x08
};
struct Array_1404C4DB0;
Element_1404C4DB0* sub_00000001404C4DB0(Array_1404C4DB0* pArray, const unsigned long long* pKey);   // 0x00000001404C4DB0

struct Target_1404C2D80
{
    char pad_0000[0x90];
    unsigned long long nId;                 // 0x90
};
struct Link_1404C2D80
{
    void* p0000;
    Target_1404C2D80* pTarget;              // 0x08
};
struct Request_1404C2D80
{
    char pad_0000[0x40];
    Link_1404C2D80* pLink;                  // 0x40
    char pad_0048[0x2C];
    int nState;                             // 0x74
    char pad_0078[0x18];
    unsigned long long nId;                 // 0x90
};
struct Requests_1404C2D80
{
    char pad_0000[0x48];
    char tPlayers[0xF2C];                   // 0x48
    bool bChanged;                          // 0xF74
};
void sub_00000001404C3F70(Requests_1404C2D80* pRequests, Request_1404C2D80* pRequest, int nMode);   // 0x00000001404C3F70
void sub_00000001404C2EC0(Requests_1404C2D80* pRequests, Request_1404C2D80* pRequest, int nMode);   // 0x00000001404C2EC0

// Ends a request: takes it off the list of the player it waits for, holding what the entry held until it is done.
// 0x00000001404C2D80
void sub_00000001404C2D80(Requests_1404C2D80* pRequests, Request_1404C2D80* pRequest)
{
    sub_00000001404C3F70(pRequests, pRequest, 1);
    Shared_1404C2D80 tHeld;
    if (pRequest->nState == 2)
    {
        Vector_1404C6040* pWaiting = &sub_00000001404C4DB0((Array_1404C4DB0*)pRequests->tPlayers, &pRequest->nId)->tWaiting;
        Element_1404C6040* pFound = Find(pWaiting, pRequest->pLink->pTarget->nId);
        tHeld.Lock(pFound->tHeld);
        pWaiting->Erase(pFound);
    }
    sub_00000001404C2EC0(pRequests, pRequest, 0);
    pRequests->bChanged = true;
}
