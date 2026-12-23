struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
typedef void* (*AllocateFunction_1412352B0)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
inline void* AllocPayload_1412352B0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocateFunction_1412352B0 pfnAllocate = (*(AllocateFunction_1412352B0**)pAllocator)[1];
    return pfnAllocate(pAllocator, nSize, 16);
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void* (*AllocateFunction2_1412352B0)(IAllocator*, unsigned long long, unsigned long long);

static inline void* AllocateFrom(IAllocator* p, unsigned long long n, unsigned long long a) { const AllocateFunction2_1412352B0 f = (*(AllocateFunction2_1412352B0**)p)[1]; return f(p, n, a); }
struct PayloadInfo_1412352B0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
struct IPayload_1412352B0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_1412352B0* pInfo);
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere);
};

// A callable kept in place or, with bit 0 set, on the heap; 1 alone is no callable.
struct Function_1412352B0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    IPayload_1412352B0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_1412352B0*)(nValue & ~1ull) : (IPayload_1412352B0*)this; }

    Function_1412352B0(const Function_1412352B0& tOther) : nValue(1)
    {
        IPayload_1412352B0* pObject = tOther.Get();
        if (pObject)
        {
            PayloadInfo_1412352B0 tInfo;
            pObject->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            void* pWhere;
            if (tInfo.bInline && nSize <= 0x28 && tInfo.nAlign <= 8)
                pWhere = this;
            else
            {
                void* const pHeap = AllocPayload_1412352B0(nSize);
                pWhere = pHeap;
                if (pHeap != this)
                    nValue = (unsigned long long)pHeap | 1;
            }
            pObject->CopyTo(pWhere);
        }
    }
};

extern const char g_00000001417E25A0[];   // 0x00000001417E25A0

// A request to a service: which one, by its hash, and what to do with it.
struct Request_1412352B0
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Function_1412352B0 tHandler;            // 0x10

    Request_1412352B0(const Function_1412352B0& tFunction) : pVtbl(g_00000001417E25A0), nService(0x1AE52686), nMethod(0x14), tHandler(tFunction) {}
    static void* operator new(unsigned long long nSize) noexcept
    {
        return AllocateFrom(GetAllocator(), nSize, 0x10);
    }
};

struct Target_1410F8740;
struct Session_1412352B0
{
    virtual Target_1410F8740* GetDispatcher();
};
struct Sessions_1412352B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Session_1412352B0* Find(unsigned int nId);
};
struct EventSinkHolder;
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
// iblis: differs this unit calls the object the holder points to, with its session lookup in slot 2
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0

// Registers a handler for one method of a service with a session's dispatcher.
// 0x00000001412352B0
void sub_00000001412352B0(unsigned int nSession, const Function_1412352B0& tHandler)
{
    Session_1412352B0* pSession = (*(Sessions_1412352B0**)&g_0000000141EBC5B8)->Find(nSession);
    if (!pSession)
        return;
    Target_1410F8740* pDispatcher = pSession->GetDispatcher();
    if (!pDispatcher)
        return;
    sub_000000014114D8B0(pDispatcher, 0x1AE5268680000014ull, 0, new Request_1412352B0(tHandler));
}
