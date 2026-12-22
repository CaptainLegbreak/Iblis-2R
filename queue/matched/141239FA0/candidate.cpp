// iblis: std:c++17
// Registers a callback for one message of a service on the channel with this id: wraps a copy of the callback in a handler
// object, removes the handler that was there and stores the new one.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

struct CallableInfo_141239FA0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_141239FA0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_141239FA0* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

struct Function_141239FA0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_141239FA0* Get() const
    {
        return bHeap ? (const Callable_141239FA0*)(nValue & ~1ull) : (const Callable_141239FA0*)this;
    }
    Function_141239FA0(const Function_141239FA0& tOther)
    {
        nValue = 1;
        const Callable_141239FA0* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_141239FA0 tInfo;
            pHeld->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            void* pWhere;
            if (tInfo.bInline && nSize <= sizeof(aStorage) && tInfo.nAlign <= 8)
            {
                pWhere = this;
            }
            else
            {
                void* pMemory = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
                pWhere = pMemory;
                if (pMemory != this)
                    nValue = (unsigned long long)pMemory | 1;
            }
            pHeld->CopyTo(pWhere);
        }
    }
};

extern const char g_00000001417E2BC0[];   // 0x00000001417E2BC0

struct Handler_141239FA0
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Function_141239FA0 tCallback;           // 0x10

    Handler_141239FA0(const Function_141239FA0& tCallback_) : pVtbl(g_00000001417E2BC0), nService(0xDBC01A89), nMethod(3), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Key_1410F8740
{
    unsigned long long nValue;
};

struct Target_1410F8740;
void sub_000000014114DC20(Target_1410F8740* pTarget, const Key_1410F8740* pKey);   // 0x000000014114DC20
struct Map_1403CEE60
{
    void** sub_00000001403CEE60(const unsigned long long& nKeyRef);   // 0x00000001403CEE60
};

struct Channel_141123970
{
    virtual Target_1410F8740* GetTarget();
};
struct Service_14123A930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_141123970* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

// 0x0000000141239FA0
void sub_0000000141239FA0(int nChannel, const Function_141239FA0& tCallback)
{
    if (Channel_141123970* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {
            Handler_141239FA0* pHandler = new Handler_141239FA0(tCallback);
            Key_1410F8740 tKey = { 0xDBC01A89C0000003ull };
            sub_000000014114DC20(pTarget, &tKey);
            if (pHandler)
            {
                void** ppSlot = reinterpret_cast<Map_1403CEE60*>(pTarget)->sub_00000001403CEE60(tKey.nValue);
                Callable_141239FA0* pOld = (Callable_141239FA0*)*ppSlot;
                *ppSlot = pHandler;
                if (pOld)
                    pOld->Destroy(1);
            }
        }
    }
}
