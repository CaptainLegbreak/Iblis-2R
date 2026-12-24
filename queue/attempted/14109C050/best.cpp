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
struct EventSink_14109C050
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_14109C050* pSink; };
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
struct Slot_14109C050
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_14109C050;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14109C050
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14109C050* pOwner;                // 0x08

    BoundArgs_14109C050(Owner_14109C050* p) : pOwner(p) {}
};
struct Bound_14109C050
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_14109C050 tArgs;              // 0x08

    Bound_14109C050(void (*pfn)(), Owner_14109C050* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14109C050(Bound_14109C050&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14109C050 : FunctionImplBase
{
    Bound_14109C050 tBound;                 // 0x08

    Holder_14109C050(Bound_14109C050&& t) : tBound(static_cast<Bound_14109C050&&>(t)) {}
};

// A held callable.   0x000000014162FAC8
struct Impl1_14109C050 : Holder_14109C050
{
    Impl1_14109C050(Bound_14109C050&& t) : Holder_14109C050(static_cast<Bound_14109C050&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x000000014162FAC8
struct Impl2_14109C050 : Holder_14109C050
{
    Impl2_14109C050(Bound_14109C050&& t) : Holder_14109C050(static_cast<Bound_14109C050&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001400C5CC0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400C5CC0
};

// A held callable.   0x000000014162FAC8
struct Impl3_14109C050 : Holder_14109C050
{
    Impl3_14109C050(Bound_14109C050&& t) : Holder_14109C050(static_cast<Bound_14109C050&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x000000014162FAC8
struct Impl4_14109C050 : Holder_14109C050
{
    Impl4_14109C050(Bound_14109C050&& t) : Holder_14109C050(static_cast<Bound_14109C050&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// A held callable.   0x000000014162FAC8
struct Impl5_14109C050 : Holder_14109C050
{
    Impl5_14109C050(Bound_14109C050&& t) : Holder_14109C050(static_cast<Bound_14109C050&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// blz::function
struct Function_14109C050
{
    Slot_14109C050 tSlot;                   // 0x00

    template <class Impl>
    Function_14109C050(Impl*, void (*pfnHandler)(), Owner_14109C050* pOwner)
    {
        ::new (this) Impl(Bound_14109C050(pfnHandler, pOwner));
    }
    __forceinline ~Function_14109C050() { Reset(); }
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
struct Callback_14109C050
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
    __forceinline Callback_14109C050(const Callback_14109C050& tOther)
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
                pWhere = sub_0000000140B3AC60()->Allocate(nSize, 0x10);
                if (pWhere != this)
                    nValue = (unsigned long long)pWhere | 1;
            }
            pHeld->CopyTo(pWhere);
        }
    }
};

// Argument 3 of the setter is unused (the original dropped its setup); what was passed there is not known.
// The handler object that the channel's target keeps for one message.
struct Handler_14109C050
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_14109C050 tCallback;           // 0x10

    __forceinline Handler_14109C050(const void* p, unsigned int service, unsigned int method, const Callback_14109C050& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_14109C050(int nChannel, const void* pVtbl, const Function_14109C050& tCallback)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_14109C050(pVtbl, nService, nMethod, (const Callback_14109C050&)tCallback));
    }
}

extern const char g_00000001416F9618[];   // 0x00000001416F9618
extern const char g_00000001416F9628[];   // 0x00000001416F9628
extern const char g_00000001416F9648[];   // 0x00000001416F9648
extern const char g_00000001416F9638[];   // 0x00000001416F9638
extern const char g_00000001416F9658[];   // 0x00000001416F9658
void sub_0000000141232B00(unsigned int nChannel);   // 0x0000000141232B00
void sub_00000001412326F0(unsigned int nChannel);   // 0x00000001412326F0
struct Context_14109D970;
struct Input_14109D970;
void sub_000000014109D970(Context_14109D970* pThis, Input_14109D970* pMsg);   // 0x000000014109D970
struct Context_14109DA70;
struct Input_14109DA70;
void sub_000000014109DA70(Context_14109DA70* pThis, Input_14109DA70* pMsg);   // 0x000000014109DA70
void sub_000000014109DB70(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014109DB70
void sub_000000014109DB80(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014109DB80
struct Update_14109DB90;
struct Owner_14109DB90
{
    void Apply(const Update_14109DB90& tUpdate);   // 0x000000014109DB90
};
struct Account_14106AF20
{
    char aUnknown0[8];
    int nChannelId;                         // 0x08
};
struct Session_14106AF20
{
    char aUnknown000[0x148];
    Account_14106AF20* pAccount;            // 0x148
};
struct Context_14106AF20
{
    char aUnknown00[0xB8];
    Session_14106AF20* pSession;            // 0xB8
};

struct Owner_14109C050
{
    void* pUnknown0;                        // 0x00
    Context_14106AF20* pContext;            // 0x08

    int GetChannelId() const { return pContext->pSession->pAccount->nChannelId; }
    void sub_000000014109C050(unsigned int nChannel);
};

// 0x000000014109C050
void Owner_14109C050::sub_000000014109C050(unsigned int nChannel)
{
    void (Owner_14109DB90::*pfnApply)(const Update_14109DB90&) = &Owner_14109DB90::Apply;
    sub_0000000141232B00(GetChannelId());
    sub_00000001412326F0(GetChannelId());
    Subscribe_14109C050<0x3FE5849E, 1>(nChannel, g_00000001416F9618, Function_14109C050((Impl1_14109C050*)nullptr, (void (*)())&sub_000000014109D970, this));
    Subscribe_14109C050<0x3FE5849E, 2>(nChannel, g_00000001416F9628, Function_14109C050((Impl2_14109C050*)nullptr, (void (*)())&sub_000000014109DA70, this));
    Subscribe_14109C050<0x3FE5849E, 3>(nChannel, g_00000001416F9648, Function_14109C050((Impl3_14109C050*)nullptr, (void (*)())&sub_000000014109DB70, this));
    Subscribe_14109C050<0x3FE5849E, 4>(nChannel, g_00000001416F9638, Function_14109C050((Impl4_14109C050*)nullptr, (void (*)())&sub_000000014109DB80, this));
    Subscribe_14109C050<0x3FE5849E, 5>(nChannel, g_00000001416F9658, Function_14109C050((Impl5_14109C050*)nullptr, *(void (**)())&pfnApply, this));
}
