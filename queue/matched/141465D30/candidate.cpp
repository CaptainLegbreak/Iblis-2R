// iblis: std:c++17
// iblis: tls:exe
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// The level that the build logs from. The body of 0x000000014144F570, inlined here.
__forceinline int LogLevel()
{
    static int s_nValue = (int)strlen("abc");
    return s_nValue;
}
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
struct Request_141465F30;
struct Shared_141465D30
{
    Request_141465F30* pObject;                 // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline Shared_141465D30(const Shared_141465D30& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep && !pRep->TryAddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared_141465D30()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
Shared_141465D30* sub_0000000140CDAD00(void* pTable, void** ppKey);   // 0x0000000140CDAD00
// iblis: differs the same function, seen through the types this unit names

// What curl says of a transfer.
struct CURLMsg
{
    int msg;                                    // 0x00
    void* easy_handle;                          // 0x08
    int result;                                 // 0x10
};
struct List_140B19870;
struct Link_140B19870;
void sub_0000000140B19870(List_140B19870* pList, Link_140B19870* pLink, void* pContext);   // 0x0000000140B19870
struct Curl_message
{
    char list[0x18];                            // 0x00
    CURLMsg extmsg;                             // 0x18
};
struct curl_llist_element
{
    void* ptr;                                  // 0x00
};
struct Curl_multi
{
    unsigned int magic;                         // 0x00
    char a04[0x1c];
    curl_llist_element* pHead;                  // 0x20
    char a28[0x10];
    unsigned long long size;                    // 0x38
    char a40[0x14a];
    bool in_callback;                           // 0x18a
};
// Curl's own function, inlined.
__forceinline CURLMsg* curl_multi_info_read(Curl_multi* multi, int* msgs_in_queue)
{
    *msgs_in_queue = 0;
    if (multi && multi->magic == 0xbab1e && !multi->in_callback && multi->size)
    {
        curl_llist_element* e = multi->pHead;
        Curl_message* msg = static_cast<Curl_message*>(e->ptr);
        sub_0000000140B19870(reinterpret_cast<List_140B19870*>(&multi->pHead), reinterpret_cast<Link_140B19870*>(e), nullptr);
        *msgs_in_queue = (int)((unsigned int)multi->size & 0x7fffffff);
        return &msg->extmsg;
    }
    return nullptr;
}
struct Handler_141465D30
{
    void* p00;                                  // 0x00
    Curl_multi* pMulti;                         // 0x08
    char a10[0x630];
    char aRequests[0x20];                       // 0x640

    void sub_0000000141465D30();
    void sub_0000000141465F30(const Shared_141465D30& tRequest, int nResult);   // 0x0000000141465F30
};

// Goes through the transfers that curl has done with.
// 0x0000000141465D30
void Handler_141465D30::sub_0000000141465D30()
{
    int nLeft;
    do
    {
        CURLMsg* const pMessage = curl_multi_info_read(pMulti, &nLeft);
        if (pMessage && pMessage->msg == 1)
        {
            const Shared_141465D30 tRequest(*sub_0000000140CDAD00(aRequests, &pMessage->easy_handle));
            if (!tRequest.pObject)
            {
                if (LogLevel() && LogLevel() <= 4)
                    sub_0000000140B57020("Telemetry", 4, "<>", 0, "CurlHttpRequestHandler: missing handle mapping");
            }
            else
                sub_0000000141465F30(tRequest, pMessage->result);
        }
    } while (nLeft);
}
