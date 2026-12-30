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
int sub_0000000140B04400(void* pObject, int nValue, ...);   // 0x0000000140B04400
int sub_000000014144F570();   // 0x000000014144F570
int sub_0000000140B4BC10(const char* szFirst, const char* szSecond);   // 0x0000000140B4BC10
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
struct ListNode_140B00910;
ListNode_140B00910* sub_0000000140B00910(ListNode_140B00910* pHead, void* pData);   // 0x0000000140B00910
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
// The curl library's own function, in line.
__forceinline ListNode_140B00910* curl_slist_append(ListNode_140B00910* pList, const char* sz)
{
    char* const szCopy = gpfn_00000001418A8DF8(sz);
    if (!szCopy)
        return nullptr;
    pList = sub_0000000140B00910(pList, szCopy);
    if (!pList)
        gpfn_00000001418A86E8(szCopy);
    return pList;
}
struct HeaderNode
{
    HeaderNode* pNext;                          // 0x00
    String_1400357E0 tName;                     // 0x08
    String_1400357E0 tValue;                    // 0x30
};
// Headers by name.
struct Headers
{
    unsigned long long nBuckets;                // 0x00
    HeaderNode** ppBuckets;                     // 0x08

    struct Iterator
    {
        HeaderNode* pNode;
        HeaderNode** ppBucket;
        HeaderNode** ppEnd;

        __forceinline Iterator(HeaderNode* p, HeaderNode** a, HeaderNode** b) : pNode(p), ppBucket(a), ppEnd(b) {}
        __forceinline void SkipEmpty()
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    return;
            }
        }
        __forceinline void operator++()
        {
            if (pNode)
                pNode = pNode->pNext;
            if (!pNode)
                SkipEmpty();
        }
    };
    __forceinline Iterator begin() const
    {
        if (ppBuckets)
        {
            Iterator it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
            if (!it.pNode)
                it.SkipEmpty();
            return it;
        }
        return Iterator(nullptr, nullptr, nullptr);
    }
};
__forceinline String_1400357E0 Add(const char* a, unsigned long long nA, const char* sz, unsigned long long n) { return static_cast<const String_1400357E0&>(String_1400357E0(a, nA).append(sz, n)); }
// One transfer of the curl library.
struct Transfer_141479870
{
    void* pCurl;                                // 0x00
    ListNode_140B00910* pHeaders;               // 0x08
    char a10[0x178];
    bool bGood;                                 // 0x188

    __forceinline void Check(int nError)
    {
        if (nError)
        {
            if (bGood)
            {
                Trace();
                bGood = false;
            }
            Trace();
        }
    }
    void sub_0000000141479F10(const Headers& tHeaders);
};
// Hands the headers to the library, except for "Expect: 100-continue": that header is switched off.
// 0x0000000141479F10
void Transfer_141479870::sub_0000000141479F10(const Headers& tHeaders)
{
    for (Headers::Iterator it = tHeaders.begin(); it.pNode; ++it)
    {
        const HeaderNode& t = *it.pNode;
        const char* const szName = t.tName.pData;
        if (sub_0000000140B4BC10("Expect", szName) == 0 && sub_0000000140B4BC10("100-continue", t.tValue.pData) == 0)
            continue;
        pHeaders = curl_slist_append(pHeaders, Add(szName, t.tName.nSize, ": ", 2).append(t.tValue.pData, t.tValue.nSize).pData);
    }
    pHeaders = curl_slist_append(pHeaders, "Expect:");
    Check(sub_0000000140B04400(pCurl, 10023, pHeaders));
}
