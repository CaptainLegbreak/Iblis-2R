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
     __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    __forceinline String_1400357E0(const char* sz) { sub_000000014005CDB0(this, sz, Length(sz)); }
    __forceinline String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    __forceinline String_1400357E0(String_1400357E0&& other)
    {
        if (!other.bNotOwned)
        {
            pData = other.pData;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
            sub_000000014005CDB0(this, other.pData, other.nSize);
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, const String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(const_cast<String_1400357E0&>(tFrom))); }
int sub_000000014144F570();   // 0x000000014144F570
// A log line that the build left out: only the level is asked for.
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
int sub_0000000140B4AAA0(const char** ppText);   // 0x0000000140B4AAA0
struct Node_14146A650
{
    char a00[0x30];
    const char* pValue;                         // 0x30
    unsigned long long nValue;                  // 0x38
};
struct Iterator_14146A650
{
    Node_14146A650* pNode;                      // 0x00
    void* pBucket;                              // 0x08
    void* pEnd;                                 // 0x10

    Iterator_14146A650(const Iterator_14146A650& t);
};
struct Headers
{
    unsigned long long nBuckets;                // 0x00
    void* ppBuckets;                            // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_14146A650 Find(const String_1400357E0& tKey);   // 0x000000014146A650
};
struct Response_14146A280
{
    char a00[0x28];
    int nStatus;                                // 0x28
    char a2c[0x2c];
    Headers tHeaders;                           // 0x58
    char a70[0x34];
    bool bDone;                                 // 0xa4
};
struct Number
{
    alignas(4) char aData[4];                   // 0x00
    bool bThere;                                // 0x04

    __forceinline int& Get() { return *reinterpret_cast<int*>(aData); }
    __forceinline const int& Get() const { return *reinterpret_cast<const int*>(aData); }
    __forceinline Number() : bThere(false) {}
    __forceinline Number(const char** p) { bThere = true; Get() = sub_0000000140B4AAA0(p); }
    __forceinline Number(const Number& t) : bThere(t.bThere)
    {
        if (bThere)
            Get() = t.Get();
    }
};
__forceinline Number GetNumber(Headers& t, const String_1400357E0& tName)
{
    const Iterator_14146A650 it = t.Find(tName);
    return it.pNode ? Number(&it.pNode->pValue) : Number();
}

struct Limits
{
    char a00[0x10];
    std::atomic<long long> nMaxMessage;         // 0x10
    std::atomic<long long> nMaxTransaction;     // 0x18

    static __forceinline bool Set(std::atomic<long long>& t, const long long& n)
    {
        const long long nOld = t.exchange(n);
        if (nOld != n)
            Trace();
        const bool bChanged1 = nOld != n;
        const bool& bChanged = bChanged1;
        return bChanged;
    }
    __forceinline bool SetMessage(Response_14146A280& t)
    {
        if (t.nStatus == 413)
        {
            const Number tNumber(GetNumber(t.tHeaders, String_1400357E0("GDP-MaxMessageSize")));
            if (tNumber.bThere)
            {
                long long n = 2000;
                if (tNumber.Get() >= 2000)
                    n = tNumber.Get();
                if (Set(nMaxMessage, n))
                    return true;
            }
        }
        return false;
    }
    __forceinline bool SetTransaction(Response_14146A280& t)
    {
        if (t.nStatus == 413)
        {
            const Number tNumber(GetNumber(t.tHeaders, String_1400357E0("GDP-MaxTransactionSize")));
            if (tNumber.bThere)
            {
                const long long n = tNumber.Get() < static_cast<int>(nMaxMessage.load()) ? nMaxMessage.load() * 5 : tNumber.Get();
                if (Set(nMaxTransaction, n))
                    return true;
            }
        }
        return false;
    }
    __forceinline bool Again(Response_14146A280& t)
    {
        const bool bMessage = SetMessage(t);
        const bool bTransaction = SetTransaction(t);
        if (bMessage || bTransaction)
            return true;
        const int nStatus = t.nStatus;
        if (nStatus < 100 && !t.bDone)
            return true;
        bool bFailed = false;
        if (nStatus >= 200 && nStatus <= 299)
        {
        }
        else if (nStatus >= 400 && nStatus <= 499)
            Trace();
        else if (nStatus >= 500 && nStatus <= 599)
        {
            Trace();
            bFailed = true;
        }
        else
            Trace();
        return nStatus == 404 || bFailed;
    }
    bool sub_000000014146A280(Response_14146A280& t);
};
// Takes the limits that a reply sends, and says whether to send again.
// 0x000000014146A280
bool Limits::sub_000000014146A280(Response_14146A280& t)
{
    const bool bNone = t.tHeaders.nCount == 0;
    if (bNone)
        return true;
    return Again(t);
}
