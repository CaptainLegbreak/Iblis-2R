// iblis: std:c++17
#include <atomic>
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


extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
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
    ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline String_1400357E0& operator=(const String_1400357E0& t) { return assign(t.pData, t.nSize); }
    __forceinline String_1400357E0& operator=(const char* sz) { return assign(sz, Length(sz)); }
};


extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                      // 0x08
    volatile long nWeaks;                       // 0x0c

    // Takes a use, unless the last one is gone.
    __forceinline bool Lock()
    {
        int n;
        do
        {
            n = nUses.load();
            if (n == 0)
                return false;
        } while (!nUses.compare_exchange_weak(n, n + 1));
        return true;
    }
    __forceinline void Release()
    {
        if (nUses.fetch_add(-1) == 1)
        {
            Destroy();
            volatile long* const pn = &nWeaks;
            long nLeft = _InterlockedExchangeAdd(pn, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
int sub_000000014144F570();   // 0x000000014144F570

// Headers by name.
struct Map_140084B00
{
    unsigned long long nBuckets;                // 0x00
    void* ppBuckets;                            // 0x08
    unsigned long long nCount;                  // 0x10
    float fMaxLoad;                             // 0x18
};
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Headers : Map_140084B00
{
    __forceinline Headers() { nBuckets = 8; nCount = 0; fMaxLoad = 1.0f; ppBuckets = nullptr; }
    __forceinline ~Headers() { sub_0000000140084B00(this); }
    String_1400357E0& sub_0000000141460340(const String_1400357E0& tKey);   // 0x0000000141460340
};
struct Response
{
    String_1400357E0 tUrl;                      // 0x00
    int nStatus;                       // 0x28
    String_1400357E0 tError;                    // 0x30
    Headers tHeaders;                           // 0x58
    String_1400357E0 tBody;                     // 0x78
    int nA0 = 0;                                // 0xA0
    bool bA4 = false; bool bA5 = false;   // 0xA4
    String_1400357E0 tA8;                       // 0xA8
};
struct Callback
{
    virtual void Destroy(int nFlags);
    virtual void Call(Response& tResponse);
};
// A function object kept in place, or outside when the lowest bit is set.
struct Function
{
    unsigned long long nTag;
    __forceinline Callback* Get() { return (*(const unsigned char*)&nTag & 1) ? reinterpret_cast<Callback*>(nTag & ~1ull) : reinterpret_cast<Callback*>(this); }
    __forceinline void operator()(Response& tResponse) { Get()->Call(tResponse); }
};
struct WeakPtr
{
    Function* pObject;                          // 0x00
    IRefCount* pRep;                            // 0x08
};
struct SharedPtr
{
    Function* pObject;                          // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline explicit SharedPtr(const WeakPtr& t) : pObject(nullptr), pRep(t.pRep)
    {
        if (pRep)
        {
            if (pRep->Lock())
                pObject = t.pObject;
            else
                pRep = nullptr;
        }
    }
    __forceinline ~SharedPtr()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
// Gives the callback, if it is still there, a response that says the client itself failed.
// The first two arguments aren't used.
// 0x0000000141465480
void sub_0000000141465480(void*, void*, const String_1400357E0& tMessage, const WeakPtr& tCallback)
{
    SharedPtr p(tCallback);
    if (p.pObject)
    {
        Response tResponse;
        tResponse.nStatus = 499;
        tResponse.tError = tMessage;
        tResponse.tHeaders.sub_0000000141460340(String_1400357E0("Content-Length", 14)) = "0";
        tResponse.tHeaders.sub_0000000141460340(String_1400357E0("GDP-Logging", 11)) = "CurlHttpRequestHandler::ReportClientError";
        (*p.pObject)(tResponse);
    }
    else if (sub_000000014144F570())
        sub_000000014144F570();
}
