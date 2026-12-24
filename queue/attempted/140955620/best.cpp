// iblis: std:c++17
#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

typedef void (*Free_141549E50)(void* pMemory, int nFlags);
extern Free_141549E50 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_1409564F0
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

void sub_00000001409564F0(Shared_1409564F0** pFirst, Shared_1409564F0** pLast);   // 0x00000001409564F0

// Intrusive reference to a shared object.
struct Ref_140955620
{
    Shared_1409564F0* p;

    Ref_140955620(Shared_1409564F0* q) : p(q)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_140955620(const Ref_140955620& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_140955620(Ref_140955620&& o) : p(nullptr)
    {
        p = o.p;
        o.p = nullptr;
    }
    ~Ref_140955620()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct RefArray_140955620
{
    Ref_140955620* pData;                       // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = (nCapacity >> 1) + nCapacity;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Ref_140955620* pNew = (Ref_140955620*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Ref_140955620), 0x10);
            Ref_140955620* pDest = pNew;
            for (Ref_140955620* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Ref_140955620(static_cast<Ref_140955620&&>(*p));
            sub_00000001409564F0(&pData->p, &(pData + nSize)->p);
            if (!bNotOwned)
            {
                Ref_140955620* pOld = pData;
                sub_0000000140B3AC60()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    __forceinline void PushBack(const Ref_140955620& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Ref_140955620* pSlot = pData + nSize;
        if ((unsigned long long)nIndex < nSize)
            new (pSlot) Ref_140955620(pData[nIndex]);
        else
            new (pSlot) Ref_140955620(tValue);
        ++nSize;
    }

};


static __forceinline Ref_140955620* Find_140955620(Ref_140955620* pFirst, Ref_140955620* pLast, const Ref_140955620& tValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tValue.p == pFirst->p)
            return pFirst;
    }
    return pLast;
}

extern RefArray_140955620 g_0000000141D64020;   // 0x0000000141D64020
extern char g_0000000141D64050[];   // 0x0000000141D64050

// Adds the object to the shared registry unless it is already there.
// 0x0000000140955620
void sub_0000000140955620(Shared_1409564F0* pObject)
{
    Ref_140955620 tRef(pObject);
    AcquireSRWLockExclusive(g_0000000141D64050);
    Ref_140955620* pEnd = g_0000000141D64020.pData + g_0000000141D64020.nSize;
    if (Find_140955620(g_0000000141D64020.pData, pEnd, tRef) == pEnd)
        g_0000000141D64020.PushBack(tRef);
    ReleaseSRWLockExclusive(g_0000000141D64050);
}
