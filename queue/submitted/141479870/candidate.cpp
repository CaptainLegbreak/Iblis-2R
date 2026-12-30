// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
};
int sub_0000000140B04400(void* pObject, int nValue, ...);   // 0x0000000140B04400
int sub_000000014144F570();   // 0x000000014144F570
struct Window_14147A1B0;
struct TextView_14147A1B0;
void sub_000000014147A1B0(Window_14147A1B0* pThis, const TextView_14147A1B0* pTitle);   // 0x000000014147A1B0
__forceinline void Trace()
{
    if (sub_000000014144F570())
        sub_000000014144F570();
}
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline void WeakAddRef() { _InterlockedExchangeAdd(&nWeaks, 1); }
    __forceinline void WeakRelease()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct Callback;
template <class T>
__forceinline void Exchange(T& a, T& b)
{
    T const t = a;
    a = b;
    b = t;
}
struct WeakPtr
{
    Callback* pObject;                          // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline WeakPtr(const WeakPtr& t) : pObject(t.pObject), pRep(t.pRep)
    {
        if (pRep)
            pRep->WeakAddRef();
    }
    __forceinline ~WeakPtr()
    {
        if (pRep)
            pRep->WeakRelease();
    }
    __forceinline WeakPtr& operator=(const WeakPtr& t)
    {
        WeakPtr tCopy(t);
        Exchange(pObject, tCopy.pObject);
        Exchange(pRep, tCopy.pRep);
        return *this;
    }
};
struct Headers;
// One transfer of the curl library.
struct Transfer_141479870
{
    void* pCurl;                                // 0x00
    char a08[8];
    WeakPtr tCallback;                          // 0x10
    char a20[0x168];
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
    void sub_0000000141479F10(const Headers& tHeaders);   // 0x0000000141479F10
    void sub_0000000141479870(const String_1400357E0& tUrl, const Headers& tHeaders, const String_1400357E0& tBody, const WeakPtr& tDone);
};
// Gets a request ready that sends a body: options 47, 80, 60 and 10165 are the library's POST, HTTPGET, POSTFIELDSIZE and COPYPOSTFIELDS.
// 0x0000000141479870
void Transfer_141479870::sub_0000000141479870(const String_1400357E0& tUrl, const Headers& tHeaders, const String_1400357E0& tBody, const WeakPtr& tDone)
{
    Check(sub_0000000140B04400(pCurl, 47, 1L));
    Check(sub_0000000140B04400(pCurl, 80, 0L));
    Check(sub_0000000140B04400(pCurl, 60, tBody.nSize));
    Check(sub_0000000140B04400(pCurl, 10165, tBody.pData));
    sub_000000014147A1B0(reinterpret_cast<Window_14147A1B0*>(this), reinterpret_cast<const TextView_14147A1B0*>(&tUrl));
    sub_0000000141479F10(tHeaders);
    tCallback = tDone;
}
