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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct CallableInfo_1411B5E30
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_1411B5E30
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_1411B5E30* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

struct Function_1411B5E30
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_1411B5E30* Get() const
    {
        return bHeap ? (const Callable_1411B5E30*)(nValue & ~1ull) : (const Callable_1411B5E30*)this;
    }
    Function_1411B5E30(const Function_1411B5E30& tOther)
    {
        nValue = 1;
        const Callable_1411B5E30* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_1411B5E30 tInfo;
            pHeld->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            void* pWhere;
            if (tInfo.bInline && nSize <= sizeof(aStorage) && tInfo.nAlign <= 8)
            {
                pWhere = this;
            }
            else
            {
                void* pMemory = sub_0000000140B3AC60()->Allocate(nSize, 0x10);
                pWhere = pMemory;
                if (pMemory != this)
                    nValue = (unsigned long long)pMemory | 1;
            }
            pHeld->CopyTo(pWhere);
        }
    }
};

extern const char g_00000001416F55E0[];   // 0x00000001416F55E0

struct Handler_1411B5E30
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Function_1411B5E30 tCallback;           // 0x10

    Handler_1411B5E30(const Function_1411B5E30& tCallback_) : pVtbl(g_00000001416F55E0), nService(0xDBC01A89), nMethod(7), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
};

struct Key_1410743A0
{
    unsigned long long nValue;
};

struct Target_1410743A0;
void sub_00000001410C95E0(Target_1410743A0* pTarget, const Key_1410743A0* pKey);   // 0x00000001410C95E0
struct Map_140383220
{
    void** sub_0000000140383220(const unsigned long long& nKeyRef);   // 0x0000000140383220
};

struct Channel_14109F240
{
    virtual Target_1410743A0* GetTarget();
};
struct Service_1411B60C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_14109F240* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

// 0x00000001411B5E30
void sub_00000001411B5E30(int nChannel, const Function_1411B5E30& tCallback)
{
    if (Channel_14109F240* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
        {
            Handler_1411B5E30* pHandler = new Handler_1411B5E30(tCallback);
            Key_1410743A0 tKey = { 0xDBC01A89C0000007ull };
            sub_00000001410C95E0(pTarget, &tKey);
            if (pHandler)
            {
                void** ppSlot = reinterpret_cast<Map_140383220*>(pTarget)->sub_0000000140383220(tKey.nValue);
                Callable_1411B5E30* pOld = (Callable_1411B5E30*)*ppSlot;
                *ppSlot = pHandler;
                if (pOld)
                    pOld->Destroy(1);
            }
        }
    }
}
