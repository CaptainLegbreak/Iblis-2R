// iblis: std:c++17
// Registers the session service and its listener on the channel, then the callbacks for two of its messages.
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)
{
    return pAllocator->Allocate(nSize, nAlign);
}
struct Target_1410743A0;
struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};
struct EventSink_141067620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_141067620* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct FunctionImplBase
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(void* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_141067620
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141067620;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_141067620
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_141067620* pOwner;                // 0x08

    BoundArgs_141067620(Owner_141067620* p) : pOwner(p) {}
};
struct Bound_141067620
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_141067620 tArgs;              // 0x08

    Bound_141067620(void (*pfn)(), Owner_141067620* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_141067620(Bound_141067620&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_141067620 : FunctionImplBase
{
    Bound_141067620 tBound;                 // 0x08

    Holder_141067620(Bound_141067620&& t) : tBound(static_cast<Bound_141067620&&>(t)) {}
};

// A held callable.   0x000000014162FAC8
struct Impl1_141067620 : Holder_141067620
{
    Impl1_141067620(Bound_141067620&& t) : Holder_141067620(static_cast<Bound_141067620&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x000000014162FAC8
struct Impl2_141067620 : Holder_141067620
{
    Impl2_141067620(Bound_141067620&& t) : Holder_141067620(static_cast<Bound_141067620&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// blz::function
struct Function_141067620
{
    Slot_141067620 tSlot;                   // 0x00

    template <class Impl>
    Function_141067620(Impl*, void (*pfnHandler)(), Owner_141067620* pOwner)
    {
        ::new (this) Impl(Bound_141067620(pfnHandler, pOwner));
    }
    __forceinline ~Function_141067620() { Reset(); }
    FunctionImplBase* Get() { return tSlot.Get(); }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)&tSlot);
        }
    }
};

void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270
struct CallableInfo_1410EB8F0C
{
    CallableInfo_1410EB8F0C() {}
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_1410EB8F0C
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_1410EB8F0C* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

// The same callable as the handler sees it: copied through its virtual functions.
struct Callback_141067620
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_1410EB8F0C* Get() const
    {
        return bHeap ? (const Callable_1410EB8F0C*)(nValue & ~1ull) : (const Callable_1410EB8F0C*)this;
    }
    __forceinline Callback_141067620(const Callback_141067620& tOther)
    {
        nValue = 1;
        const Callable_1410EB8F0C* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_1410EB8F0C tInfo;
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

// Argument 3 of the setter is unused (the original dropped its setup); what was passed there is not known.
// The handler object that the channel's target keeps for one message.
struct Handler_141067620
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_141067620 tCallback;           // 0x10

    __forceinline Handler_141067620(const void* p, unsigned int service, unsigned int method, const Callback_141067620& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_141067620(int nChannel, const void* pVtbl, const Function_141067620& tCallback)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_141067620(pVtbl, nService, nMethod, (const Callback_141067620&)tCallback));
    }
}

extern const char g_00000001416F25B8[];   // 0x00000001416F25B8
extern const char g_00000001416F25C8[];   // 0x00000001416F25C8
void sub_00000001412282F0(unsigned int nChannel);   // 0x00000001412282F0
void sub_0000000141228880(unsigned int nChannel);   // 0x0000000141228880
void sub_0000000141067F10();   // 0x0000000141067F10
struct Reply_1410680F0;
struct Session_1410680F0
{
    void OnReply(const Reply_1410680F0& tReply);   // 0x00000001410680F0
};

struct Owner_141067620
{
    void sub_0000000141067620(unsigned int nChannel);
};

// 0x0000000141067620
void Owner_141067620::sub_0000000141067620(unsigned int nChannel)
{
    void (Session_1410680F0::*pfnReply)(const Reply_1410680F0&) = &Session_1410680F0::OnReply;
    sub_00000001412282F0(nChannel);
    sub_0000000141228880(nChannel);
    Subscribe_141067620<0x7FE36B32, 1>(nChannel, g_00000001416F25B8, Function_141067620((Impl1_141067620*)nullptr, &sub_0000000141067F10, this));
    Subscribe_141067620<0x7FE36B32, 2>(nChannel, g_00000001416F25C8, Function_141067620((Impl2_141067620*)nullptr, *(void (**)())&pfnReply, this));
}
