// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};

struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline bool TryAddUse()
    {
        long n = nUses;
        while (n != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct Object_143671220_1;
struct Request_141464EB0
{
    Object_143671220_1* pEasy;                                // 0x00
};
struct Shared_141464EB0
{
    Request_141464EB0* pObject;                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared_141464EB0(const Shared_141464EB0& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared_141464EB0()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
int sub_000000014144F570();   // 0x000000014144F570
struct Object_143671220;
struct Object_143671220_1;
int sub_0000000140AFD2C0(Object_143671220* pMulti, Object_143671220_1* pEasy);   // 0x0000000140AFD2C0
struct Curl_multi;
enum CURLMcode { CURLM_OK = 0 };
CURLMcode sub_0000000140AFF6E0(Curl_multi* pMulti);   // 0x0000000140AFF6E0
void sub_0000000140AFC2C0();   // 0x0000000140AFC2C0
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
extern const char g_0000000141731BC4[5];   // 0x0000000141731BC4
extern void* const g_0000000141731F50[];   // 0x0000000141731F50

struct Node_141464EB0
{
    Node_141464EB0* pNext;                      // 0x00
    void* pKey;                                 // 0x08
    Shared_141464EB0 tValue;                    // 0x10
};
struct Allocator_141464EB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__forceinline Allocator_141464EB0* GetAllocator() { return reinterpret_cast<Allocator_141464EB0*>(FOG_GetAllocator()); }
struct Iterator_141464EB0
{
    Node_141464EB0* pNode;
    Node_141464EB0** ppBucket;
    Node_141464EB0** ppEnd;

    __forceinline Iterator_141464EB0() : pNode(nullptr), ppBucket(nullptr), ppEnd(nullptr) {}
    __forceinline void Skip()
    {
        if (pNode <= (Node_141464EB0*)0)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
    __forceinline void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};
struct Requests_141464EB0
{
    unsigned long long nBuckets;                // 0x00
    Node_141464EB0** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10
    float fLoad;                                // 0x18

    __forceinline ~Requests_141464EB0() { sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(this)); }
    __forceinline Iterator_141464EB0 begin()
    {
        Iterator_141464EB0 t;
        if (ppBuckets)
        {
            t.ppBucket = ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            t.pNode = *t.ppBucket;
            t.Skip();
        }
        return t;
    }
    __forceinline void clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long n = 0; n < nBuckets; ++n)
            {
                Node_141464EB0* p = ppBuckets[n];
                while (p)
                {
                    Node_141464EB0* const pNext = p->pNext;
                    p->~Node_141464EB0();
                    GetAllocator()->Free(p);
                    p = pNext;
                }
                ppBuckets[n] = nullptr;
            }
        }
        nCount = 0;
    }
};
// Tells of a failed call to curl; the build leaves the message out.
__forceinline void Check(int nResult, const String_1400357E0& tWhere)
{
    if (nResult != 0 && sub_000000014144F570() && sub_000000014144F570() <= 5) {}
}
struct Object_141464E50
{
    void* const* pVTable;                       // 0x00
    Curl_multi* pMulti;                         // 0x08
    void* p10;                                  // 0x10
    char a18[0x628];
    Requests_141464EB0 tRequests;               // 0x640

    ~Object_141464E50();
};
// Takes every transfer off curl's list, then gives the list up.
// 0x0000000141464EB0
Object_141464E50::~Object_141464E50()
{
    pVTable = g_0000000141731F50;
    p10 = nullptr;
    for (Iterator_141464EB0 t = tRequests.begin(); t.pNode; t.Next())
    {
        const Shared_141464EB0 tRequest(t.pNode->tValue);
        Check(sub_0000000140AFD2C0(reinterpret_cast<Object_143671220*>(pMulti), tRequest.pObject->pEasy), String_1400357E0(g_0000000141731BC4, 4));
    }
    tRequests.clear();
    Check(sub_0000000140AFF6E0(pMulti), String_1400357E0(g_0000000141731BC4, 4));
    sub_0000000140AFC2C0();
}
