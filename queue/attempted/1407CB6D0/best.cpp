#include <atomic>
#include <string.h>
#pragma intrinsic(memcmp, strlen)

struct Ref_7CA1F0;
struct RefVTable_7CA1F0{void(*slot0)();void(*slot1)();void(*Destroy)(Ref_7CA1F0*);void(*Delete)(Ref_7CA1F0*);};
struct Ref_7CA1F0{const RefVTable_7CA1F0*table;std::atomic<long>uses,weaks;};
struct Weak_7CA1F0{void*object;Ref_7CA1F0*rep;};
struct Owner_7CA1F0{char prefix[0x398];Weak_7CA1F0 weak;};
template<class T>struct Pointer_7CA1F0{T*value;Pointer_7CA1F0(){}Pointer_7CA1F0&operator=(T*p){value=p;return *this;}operator T*()const{return value;}T*operator->()const{return value;}};
struct Shared_7CA1F0{Pointer_7CA1F0<void>object;Pointer_7CA1F0<Ref_7CA1F0>rep;Owner_7CA1F0*owner;Shared_7CA1F0(Owner_7CA1F0*);};

struct D2FileTimeStrc { unsigned int dwLowDateTime; unsigned int dwHighDateTime; };
struct D2CriticalSectionStrc;
struct D2LockStrc { D2CriticalSectionStrc* pSection; };
void sub_0000000140090F10(D2FileTimeStrc tTime, D2LockStrc& tLock);   // 0x0000000140090F10
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pSection);

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

static inline bool IncrementIfLive_7CB6D0(Ref_7CA1F0* r)
{
    long volatile* pUses = (long volatile*)&r->uses;
    long nCount = *pUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(pUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

static inline void Release_7CB6D0(Ref_7CA1F0* r)
{
    if (r && r->uses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        r->table->Destroy(r);
        if (r->weaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
            r->table->Delete(r);
    }
}

// The entry's own name sits at its start.
struct Name_7CB6D0 { const char* pData; unsigned long long nSize; };

// Holds the entry's lock for the scope.
struct Guard_7CB6D0
{
    void* pObject;
    Ref_7CA1F0* pRep;
    Owner_7CA1F0* pOwner;

    Guard_7CB6D0(const Shared_7CA1F0& shared)
    {
        pObject = shared.object;
        pRep = shared.rep;
        if (pRep && !IncrementIfLive_7CB6D0(pRep))
            pObject = nullptr;
        pOwner = shared.owner;
        sub_0000000140090F10(*(D2FileTimeStrc*)this, *(D2LockStrc*)this);
    }

    ~Guard_7CB6D0()
    {
        LeaveCriticalSection((D2CriticalSectionStrc*)pObject);
        Release_7CB6D0(pRep);
    }
};

struct Bucket_7CB6D0
{
    Owner_7CA1F0** ppEntries;       // 0x00
    unsigned long long nEntries;    // 0x08
    char pad10[0x110];
};

struct Result_7CB6D0
{
    void* pObject;          // 0x00
    Ref_7CA1F0* pRep;       // 0x08
    Owner_7CA1F0* pOwner;   // 0x10
    bool bFound;            // 0x18
};

struct Table_7CB6D0
{
    char pad00[0xA0];
    Bucket_7CB6D0 aBuckets[1];      // 0xA0

    Result_7CB6D0 Find(unsigned int nBucket, const char* pName);
};

// 0x00000001407CB6D0
Result_7CB6D0 Table_7CB6D0::Find(unsigned int nBucket, const char* pName)
{
    Result_7CB6D0 tResult;
    Bucket_7CB6D0& tBucket = aBuckets[nBucket];
    for (Owner_7CA1F0** pp = tBucket.ppEntries, **ppEnd = tBucket.ppEntries + tBucket.nEntries; pp != ppEnd; ++pp)
    {
        Shared_7CA1F0 tShared(*pp);
        int nCompare;
        {
            Guard_7CB6D0 tGuard(tShared);
            unsigned long long nLength = strlen(pName);
            const Name_7CB6D0* pEntryName = (const Name_7CB6D0*)tGuard.pOwner;
            unsigned long long nSize = pEntryName->nSize;
            unsigned long long nCount = nLength >= nSize ? nSize : nLength;
            nCompare = 0;
            if (nCount)
                nCompare = memcmp(pEntryName->pData, pName, nCount);
            if (!nCompare)
                nCompare = (int)(nSize - nLength);
        }
        if (!nCompare)
        {
            tResult.pObject = tShared.object;
            tResult.pRep = tShared.rep;
            tResult.pOwner = tShared.owner;
            tResult.bFound = true;
            return tResult;
        }
        if (tShared.rep && tShared.rep->uses.fetch_sub(1, std::memory_order_acq_rel) == 1)
        {
            tShared.rep->table->Destroy(tShared.rep);
            if (tShared.rep->weaks.fetch_sub(1, std::memory_order_acq_rel) == 1)
                tShared.rep->table->Delete(tShared.rep);
        }
    }
    tResult.bFound = false;
    return tResult;
}
