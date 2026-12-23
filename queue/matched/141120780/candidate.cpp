// iblis: std:c++17
// Registers the whisper service and its listener on the channel, then the callbacks for five of its messages.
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

__forceinline void* AllocFrom(IAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign)
{
    return pAllocator->Allocate(nSize, nAlign);
}
struct Target_1410F8740;
struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};
struct EventSink_141120780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_141120780* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_141120780
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141120780;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_141120780
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_141120780* pOwner;                // 0x08

    BoundArgs_141120780(Owner_141120780* p) : pOwner(p) {}
};
struct Bound_141120780
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_141120780 tArgs;              // 0x08

    Bound_141120780(void (*pfn)(), Owner_141120780* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_141120780(Bound_141120780&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_141120780 : FunctionImplBase
{
    Bound_141120780 tBound;                 // 0x08

    Holder_141120780(Bound_141120780&& t) : tBound(static_cast<Bound_141120780&&>(t)) {}
};

// A held callable.   0x00000001417363A0
struct Impl1_141120780 : Holder_141120780
{
    Impl1_141120780(Bound_141120780&& t) : Holder_141120780(static_cast<Bound_141120780&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x000000014171B3A8
struct Impl2_141120780 : Holder_141120780
{
    Impl2_141120780(Bound_141120780&& t) : Holder_141120780(static_cast<Bound_141120780&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001400DD4D0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400DD4D0
};

// A held callable.   0x00000001417363A0
struct Impl3_141120780 : Holder_141120780
{
    Impl3_141120780(Bound_141120780&& t) : Holder_141120780(static_cast<Bound_141120780&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x00000001417363A0
struct Impl4_141120780 : Holder_141120780
{
    Impl4_141120780(Bound_141120780&& t) : Holder_141120780(static_cast<Bound_141120780&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x00000001417363A0
struct Impl5_141120780 : Holder_141120780
{
    Impl5_141120780(Bound_141120780&& t) : Holder_141120780(static_cast<Bound_141120780&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// blz::function
struct Function_141120780
{
    Slot_141120780 tSlot;                   // 0x00

    template <class Impl>
    Function_141120780(Impl*, void (*pfnHandler)(), Owner_141120780* pOwner)
    {
        ::new (this) Impl(Bound_141120780(pfnHandler, pOwner));
    }
    __forceinline ~Function_141120780() { Reset(); }
    FunctionImplBase* Get() { return tSlot.Get(); }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tSlot);
        }
    }
};

void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0
struct CallableInfo_141120780C
{
    CallableInfo_141120780C() {}
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_141120780C
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_141120780C* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

// The same callable as the handler sees it: copied through its virtual functions.
struct Callback_141120780
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_141120780C* Get() const
    {
        return bHeap ? (const Callable_141120780C*)(nValue & ~1ull) : (const Callable_141120780C*)this;
    }
    __forceinline Callback_141120780(const Callback_141120780& tOther)
    {
        nValue = 1;
        const Callable_141120780C* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_141120780C tInfo;
            pHeld->GetInfo(&tInfo);
            const unsigned long long nSize = tInfo.nSize;
            void* pWhere;
            if (tInfo.bInline && nSize <= sizeof(aStorage) && tInfo.nAlign <= 8)
                pWhere = this;
            else
            {
                pWhere = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
                if (pWhere != this)
                    nValue = (unsigned long long)pWhere | 1;
            }
            pHeld->CopyTo(pWhere);
        }
    }
};

// Argument 3 of the setter is unused (the original dropped its setup); what was passed there is not known.
// The handler object that the channel's target keeps for one message.
struct Handler_141120780
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_141120780 tCallback;           // 0x10

    __forceinline Handler_141120780(const void* p, unsigned int service, unsigned int method, const Callback_141120780& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_141120780(int nChannel, const void* pVtbl, const Function_141120780& tCallback)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_141120780(pVtbl, nService, nMethod, (const Callback_141120780&)tCallback));
    }
}

extern const char g_00000001417E6C58[];   // 0x00000001417E6C58
extern const char g_00000001417E6C98[];   // 0x00000001417E6C98
extern const char g_00000001417E6C68[];   // 0x00000001417E6C68
extern const char g_00000001417E6C88[];   // 0x00000001417E6C88
extern const char g_00000001417E6C78[];   // 0x00000001417E6C78
void sub_00000001412B7650(unsigned int nChannel);   // 0x00000001412B7650
void sub_00000001412B7240(unsigned int nChannel);   // 0x00000001412B7240
struct Context_1411220A0;
struct Input_1411220A0;
void sub_00000001411220A0(Context_1411220A0* pThis, Input_1411220A0* pMsg);   // 0x00000001411220A0
struct Context_1411221A0;
struct Input_1411221A0;
void sub_00000001411221A0(Context_1411221A0* pThis, Input_1411221A0* pMsg);   // 0x00000001411221A0
void sub_00000001411222A0(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001411222A0
void sub_00000001411222B0(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001411222B0
struct Update_1411222C0;
struct Owner_1411222C0
{
    void Apply(const Update_1411222C0& tUpdate);   // 0x00000001411222C0
};
struct Account_1410EF200
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_1410EF200
{
    char aUnknown000[0x148];
    Account_1410EF200* pAccount;            // 0x148
};
struct Context_1410EF200
{
    char aUnknown00[0xB8];
    Session_1410EF200* pSession;            // 0xB8
};

struct Owner_141120780
{
    void* pUnknown0;                        // 0x00
    Context_1410EF200* pContext;            // 0x08

    int GetChannelId() const { return pContext->pSession->pAccount->nChannelId; }
    void sub_0000000141120780(unsigned int nChannel);
};

// 0x0000000141120780
void Owner_141120780::sub_0000000141120780(unsigned int nChannel)
{
    void (Owner_1411222C0::*pfnApply)(const Update_1411222C0&) = &Owner_1411222C0::Apply;
    sub_00000001412B7650(GetChannelId());
    sub_00000001412B7240(GetChannelId());
    Subscribe_141120780<0x3FE5849E, 1>(nChannel, g_00000001417E6C58, Function_141120780((Impl1_141120780*)nullptr, (void (*)())&sub_00000001411220A0, this));
    Subscribe_141120780<0x3FE5849E, 2>(nChannel, g_00000001417E6C98, Function_141120780((Impl2_141120780*)nullptr, (void (*)())&sub_00000001411221A0, this));
    Subscribe_141120780<0x3FE5849E, 3>(nChannel, g_00000001417E6C68, Function_141120780((Impl3_141120780*)nullptr, (void (*)())&sub_00000001411222A0, this));
    Subscribe_141120780<0x3FE5849E, 4>(nChannel, g_00000001417E6C88, Function_141120780((Impl4_141120780*)nullptr, (void (*)())&sub_00000001411222B0, this));
    Subscribe_141120780<0x3FE5849E, 5>(nChannel, g_00000001417E6C78, Function_141120780((Impl5_141120780*)nullptr, *(void (**)())&pfnApply, this));
}
