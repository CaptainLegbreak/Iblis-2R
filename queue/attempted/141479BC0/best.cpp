// iblis: std:c++17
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
     __forceinline void clear() { *pData = 0; nSize = 0; }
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
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8
struct curl_mime;
void sub_0000000140B36670(curl_mime* p);   // 0x0000000140B36670
struct ListNode_140B00910
{
    char* szData;                               // 0x00
    ListNode_140B00910* pNext;                  // 0x08
};
// The curl library's own function, in line.
__forceinline void curl_slist_free_all(ListNode_140B00910* pList)
{
    if (!pList)
        return;
    ListNode_140B00910* pItem = pList;
    ListNode_140B00910* pNext;
    do
    {
        pNext = pItem->pNext;
        gpfn_00000001418A86E8(pItem->szData);
        pItem->szData = nullptr;
        gpfn_00000001418A86E8(pItem);
        pItem = pNext;
    } while (pNext);
}
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline void WeakRelease()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct Callback;
struct WeakPtr
{
    Callback* pObject;                          // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline void reset()
    {
        pObject = nullptr;
        IRefCount* const p = pRep;
        pRep = nullptr;
        if (p)
            p->WeakRelease();
    }
};
// The library's stream over a text.
struct StringBuffer
{
    const void* pVtbl;                          // 0x00
    char* pGetStart;                            // 0x08
    char* pGet;                                 // 0x10
    char* pGetEnd;                              // 0x18
    char* pPutStart;                            // 0x20
    char* pPut;                                 // 0x28
    char* pPutEnd;                              // 0x30
    String_1400357E0 tText;                     // 0x38
    int nMode;                                  // 0x60

    __forceinline void SetGet(char* a, char* b, char* c) { pGetStart = a; pGet = b; pGetEnd = c; }
    __forceinline void SetPut(char* a, char* b, char* c) { pPutStart = a; pPut = b; pPutEnd = c; }
    __forceinline void Init()
    {
        if (nMode & 8)
            SetGet(tText.pData, tText.pData, tText.pData + tText.nSize);
        else
            SetGet(nullptr, nullptr, nullptr);
        if (nMode & 0x10)
            SetPut(tText.pData, tText.pData, tText.pData + tText.nCapacity);
        else
            SetPut(nullptr, nullptr, nullptr);
    }
    __forceinline void str(const String_1400357E0& t)
    {
        Move(tText, t);
        Init();
    }
};
struct Ios
{
    const void* pVtbl;                          // 0x00
    StringBuffer* pBuffer;                      // 0x08
    struct State { int n; };
    union
    {
        int nState;                             // 0x10
        State tState;
    };

    __forceinline void SetState(int n) { nState = n; }
    __forceinline void Set(int n)
    {
        nState = n;
        if (!pBuffer)
            Set2(nState | 1);
    }
    __forceinline void Set2(int n)
    {
        nState = n;
        if (!pBuffer)
            nState |= 1;
    }
    __forceinline void Raise(int n) { SetState(nState | n); }
    __forceinline void clear()
    {
        *const_cast<volatile int*>(&nState) = 0;
        if (!pBuffer)
            nState = 1;
    }
};
struct InStream : virtual Ios
{
    unsigned long long nRead;                   // 0x08
};
struct OutStream : virtual Ios
{
};
struct StringStream : InStream, OutStream
{
    StringBuffer tBuffer;                       // 0x18

    __forceinline void Reset()
    {
        tBuffer.str(String_1400357E0());
        clear();
    }
};
// One transfer of the curl library.
struct Transfer_141479870
{
    void* pCurl;                                // 0x00
    ListNode_140B00910* pHeaders;               // 0x08
    WeakPtr tCallback;                          // 0x10
    String_1400357E0 tUrl;                      // 0x20
    StringStream tHeader;                       // 0x48
    StringStream tBody;                         // 0xe0
    curl_mime* pMime;                           // 0x178
    void* p180;                                 // 0x180
    bool bGood;                                 // 0x188

    void sub_00000001414794A0();   // 0x00000001414794A0
    void sub_0000000141479BC0();
};
// Gets the transfer ready for the next request.
// 0x0000000141479BC0
void Transfer_141479870::sub_0000000141479BC0()
{
    sub_0000000140B36670(pMime);
    pMime = nullptr;
    p180 = nullptr;
    curl_slist_free_all(pHeaders);
    pHeaders = nullptr;
    tUrl.clear();
    tHeader.Reset();
    tBody.Reset();
    tCallback.reset();
    bGood = false;
    sub_00000001414794A0();
}
