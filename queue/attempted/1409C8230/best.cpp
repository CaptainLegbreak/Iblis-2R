// iblis: std:c++17
#include <intrin.h>
#include <new>

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

typedef void (*Free_1415D8670)(void* pMemory, int nFlags);
extern Free_1415D8670 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_1409C9100
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

void sub_00000001409C9100(Shared_1409C9100** pFirst, Shared_1409C9100** pLast);   // 0x00000001409C9100

// Intrusive reference to a shared object.
struct Ref_1409C8230
{
    Shared_1409C9100* p;

    Ref_1409C8230(Shared_1409C9100* q) : p(q)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_1409C8230(const Ref_1409C8230& o) : p(o.p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    Ref_1409C8230(Ref_1409C8230&& o) : p(nullptr)
    {
        p = o.p;
        o.p = nullptr;
    }
    ~Ref_1409C8230()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct RefArray_1409C8230
{
    Ref_1409C8230* pData;                       // 0x00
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
            Ref_1409C8230* pNew = (Ref_1409C8230*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Ref_1409C8230), 0x10);
            Ref_1409C8230* pDest = pNew;
            for (Ref_1409C8230* p = pData, *pEnd = pData + nSize; p != pEnd; ++p, ++pDest)
                new (pDest) Ref_1409C8230(static_cast<Ref_1409C8230&&>(*p));
            sub_00000001409C9100(&pData->p, &(pData + nSize)->p);
            if (!bNotOwned)
            {
                Ref_1409C8230* pOld = pData;
                sub_0000000140BB4BD0()->Free(pOld);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }

    __forceinline void PushBack(const Ref_1409C8230& tValue)
    {
        long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Ref_1409C8230* pSlot = pData + nSize;
        if ((unsigned long long)nIndex < nSize)
            new (pSlot) Ref_1409C8230(pData[nIndex]);
        else
            new (pSlot) Ref_1409C8230(tValue);
        ++nSize;
    }

};


static __forceinline Ref_1409C8230* Find_1409C8230(Ref_1409C8230* pFirst, Ref_1409C8230* pLast, const Ref_1409C8230& tValue)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (tValue.p == pFirst->p)
            return pFirst;
    }
    return pLast;
}

extern RefArray_1409C8230 g_0000000141E532D0;   // 0x0000000141E532D0
extern char g_0000000141E53300[];   // 0x0000000141E53300

// Adds the object to the shared registry unless it is already there.
// 0x00000001409C8230
void sub_00000001409C8230(Shared_1409C9100* pObject)
{
    Ref_1409C8230 tRef(pObject);
    AcquireSRWLockExclusive(g_0000000141E53300);
    Ref_1409C8230* pEnd = g_0000000141E532D0.pData + g_0000000141E532D0.nSize;
    if (Find_1409C8230(g_0000000141E532D0.pData, pEnd, tRef) == pEnd)
        g_0000000141E532D0.PushBack(tRef);
    ReleaseSRWLockExclusive(g_0000000141E53300);
}
