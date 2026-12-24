union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Registry_140244490
{
    char bEnabled;
};
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490

// What a held callable reports about itself before it is copied.
struct Layout_1402A3E80
{
    unsigned long long nSize;    // 0x00
    unsigned long long nAlign;   // 0x08
    bool bCanBeInline;           // 0x10
};

// The callable held in a listener: slot 0 destroys it, slot 1 calls it, slot 2 reports its size, slot 4 copies it.
struct Callable_1402A3E80
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(void* pEvent);
    virtual void GetLayout(Layout_1402A3E80* pLayout);
    virtual void Slot3();
    virtual void CopyTo(void* pDest);
};

// A listener: a small-buffer callable (inline, or a heap pointer tagged with bit 0) and one captured word.
struct Listener_1402A3E80
{
    union
    {
        unsigned char aInline[0x28];
        unsigned long long nTagged;
        Tagged14005F1C0 tTag;
    };
    void* pContext;              // 0x28

    __forceinline Callable_1402A3E80* Get()
    {
        return tTag.bHeap ? (Callable_1402A3E80*)(nTagged & ~1ull) : (Callable_1402A3E80*)this;
    }

    __forceinline Listener_1402A3E80(Listener_1402A3E80& from, Layout_1402A3E80& tLayout)
    {
        nTagged = 1;
        Callable_1402A3E80* pFrom = from.Get();
        if (pFrom)
        {
            pFrom->GetLayout(&tLayout);
            unsigned long long nSize = tLayout.nSize;
            void* pDest;
            if (tLayout.bCanBeInline && nSize <= 0x28 && tLayout.nAlign <= 8)
                pDest = this;
            else
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
                pDest = pfnAlloc(pAllocator, nSize, 16);
                if (pDest != this)
                    nTagged = (unsigned long long)pDest | 1;
            }
            pFrom->CopyTo(pDest);
        }
        pContext = from.pContext;
    }

    __forceinline ~Listener_1402A3E80()
    {
        if (Callable_1402A3E80* pCallable = Get())
        {
            pCallable->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct ListenerArray_1402A3E80
{
    Listener_1402A3E80* pData;   // 0x00
    long long nCount;            // 0x08
};

// Calls every listener with the event, each through a copy, while the registry is enabled.
// 0x00000001402A3E80
void sub_00000001402A3E80(ListenerArray_1402A3E80* pListeners, void* pEvent)
{
    if (!sub_0000000140244490()->bEnabled)
        return;
    for (Listener_1402A3E80* p = pListeners->pData; p != pListeners->pData + pListeners->nCount; ++p)
    {
        Layout_1402A3E80 tLayout;
        Listener_1402A3E80 tCopy(*p, tLayout);
        if (Callable_1402A3E80* pCallable = tCopy.Get())
            pCallable->Invoke(pEvent);
    }
}
