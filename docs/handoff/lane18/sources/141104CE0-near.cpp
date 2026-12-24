// iblis: std:c++17
// Registers a callback for every message of the channel and channel membership listeners on the channel with this id.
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
struct EventSink_141104CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_141104CE0* pSink; };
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
struct Slot_141104CE0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141104CE0;

// The part of a held callable that doesn't depend on the message: the owner it was made for.
struct Holder_141104CE0 : FunctionImplBase
{
    Owner_141104CE0* pOwner;                // 0x08

    Holder_141104CE0(Owner_141104CE0* p) : pOwner(p) {}
};

// The callable for message 0x018007BE, 1.   0x00000001417BE958
struct Impl1_141104CE0 : Holder_141104CE0
{
    Impl1_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110F080
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110F060
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110F060
};

// The callable for message 0x018007BE, 2.   0x00000001417BEE98
struct Impl2_141104CE0 : Holder_141104CE0
{
    Impl2_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EF60
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EF20
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EF40
};

// The callable for message 0x018007BE, 3.   0x00000001417BEBF8
struct Impl3_141104CE0 : Holder_141104CE0
{
    Impl3_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EE50
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EE30
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EE30
};

// The callable for message 0x018007BE, 4.   0x00000001417BECB8
struct Impl4_141104CE0 : Holder_141104CE0
{
    Impl4_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EC90
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EC70
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EC70
};

// The callable for message 0x1AE52686, 3.   0x00000001417BEE38
struct Impl5_141104CE0 : Holder_141104CE0
{
    Impl5_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EC60
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EC40
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EC40
};

// The callable for message 0x1AE52686, 4.   0x00000001417BF118
struct Impl6_141104CE0 : Holder_141104CE0
{
    Impl6_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EB30
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EB10
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EB10
};

// The callable for message 0x1AE52686, 5.   0x00000001417BEC58
struct Impl7_141104CE0 : Holder_141104CE0
{
    Impl7_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110EB00
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110EAE0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EAE0
};

// The callable for message 0x1AE52686, 6.   0x00000001417BEB38
struct Impl8_141104CE0 : Holder_141104CE0
{
    Impl8_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E9D0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E9B0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E9B0
};

// The callable for message 0x1AE52686, 10.   0x00000001417BEA18
struct Impl9_141104CE0 : Holder_141104CE0
{
    Impl9_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E8A0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E880
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E880
};

// The callable for message 0x1AE52686, 11.   0x00000001417BF028
struct Impl10_141104CE0 : Holder_141104CE0
{
    Impl10_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E770
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E750
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E750
};

// The callable for message 0x1AE52686, 16.   0x00000001417BEB98
struct Impl11_141104CE0 : Holder_141104CE0
{
    Impl11_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E600
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E5E0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E5E0
};

// The callable for message 0x1AE52686, 17.   0x00000001417BF148
struct Impl12_141104CE0 : Holder_141104CE0
{
    Impl12_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E490
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E470
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E470
};

// The callable for message 0x1AE52686, 18.   0x00000001417BE8F8
struct Impl13_141104CE0 : Holder_141104CE0
{
    Impl13_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E460
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E440
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E440
};

// The callable for message 0x1AE52686, 19.   0x00000001417BEAA8
struct Impl14_141104CE0 : Holder_141104CE0
{
    Impl14_141104CE0(Owner_141104CE0* p) : Holder_141104CE0(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F330
    virtual void Invoke();   // 0x000000014110E330
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014110E2F0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E310
};

// blz::function
struct Function_141104CE0
{
    Slot_141104CE0 tSlot;                   // 0x00

    Function_141104CE0() { tSlot.nValue = 1; }
    template <class Impl>
    Function_141104CE0(Impl*, Owner_141104CE0* pOwner)
    {
        ::new (this) Impl(pOwner);
    }
    __forceinline ~Function_141104CE0() { Reset(); }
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
struct CallableInfo_141104CE0C
{
    CallableInfo_141104CE0C() {}
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_141104CE0C
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_141104CE0C* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

// The same callable as the handler sees it: copied through its virtual functions.
struct Callback_141104CE0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_141104CE0C* Get() const
    {
        return bHeap ? (const Callable_141104CE0C*)(nValue & ~1ull) : (const Callable_141104CE0C*)this;
    }
    __forceinline Callback_141104CE0(const Callback_141104CE0& tOther)
    {
        nValue = 1;
        const Callable_141104CE0C* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_141104CE0C tInfo;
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
struct Handler_141104CE0
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_141104CE0 tCallback;           // 0x10

    __forceinline Handler_141104CE0(const void* p, unsigned int service, unsigned int method, const Callback_141104CE0& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_141104CE0(int nChannel, const void* pVtbl, const Function_141104CE0& tCallback)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_141104CE0(pVtbl, nService, nMethod, (const Callback_141104CE0&)tCallback));
    }
}

extern const char g_00000001417E24E0[];   // 0x00000001417E24E0
extern const char g_00000001417E24F0[];   // 0x00000001417E24F0
extern const char g_00000001417E2500[];   // 0x00000001417E2500
extern const char g_00000001417E24D0[];   // 0x00000001417E24D0
extern const char g_00000001417E2570[];   // 0x00000001417E2570
extern const char g_00000001417E2540[];   // 0x00000001417E2540
extern const char g_00000001417E2590[];   // 0x00000001417E2590
extern const char g_00000001417E25C0[];   // 0x00000001417E25C0
extern const char g_00000001417E25B0[];   // 0x00000001417E25B0
extern const char g_00000001417E2580[];   // 0x00000001417E2580
extern const char g_00000001417E2550[];   // 0x00000001417E2550
extern const char g_00000001417E2560[];   // 0x00000001417E2560
extern const char g_00000001417E25E0[];   // 0x00000001417E25E0
extern const char g_00000001417E25D0[];   // 0x00000001417E25D0
union SmallObjectHolder;
struct Callable;
void sub_00000001407C0770(SmallObjectHolder* pHolder);   // 0x00000001407C0770
Callable* sub_000000014110C9E0(SmallObjectHolder* pHolder, void* const* ppCapture);   // 0x000000014110C9E0
struct Function_1412352B0;
void sub_00000001412352B0(unsigned int nSession, const Function_1412352B0& tHandler);   // 0x00000001412352B0

// What the last callable keeps: the owner.
struct Capture_141104CE0
{
    void* pOwner;                           // 0x00

    Capture_141104CE0(void* p) : pOwner(p) {}
};

// A callable whose destructor the original calls instead of inlining it.
struct Function2_141104CE0
{
    Slot_141104CE0 tSlot;                   // 0x00

    Function2_141104CE0() { tSlot.nValue = 1; }
    template <class Impl>
    Function2_141104CE0(Impl*, Owner_141104CE0* pOwner)
    {
        ::new (this) Impl(pOwner);
    }
    template <class T>
    __forceinline Function2_141104CE0(const T& tCapture)
    {
        tSlot.nValue = 1;
        sub_000000014110C9E0((SmallObjectHolder*)this, &tCapture.pOwner);
    }
    __forceinline ~Function2_141104CE0() { sub_00000001407C0770((SmallObjectHolder*)this); }
};

struct Owner_141104CE0
{
    void sub_0000000141104CE0(unsigned int nChannel);
};

// 0x0000000141104CE0
void Owner_141104CE0::sub_0000000141104CE0(unsigned int nChannel)
{
    Subscribe_141104CE0<0x018007BE, 1>(nChannel, g_00000001417E24E0, Function_141104CE0((Impl1_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x018007BE, 2>(nChannel, g_00000001417E24F0, Function_141104CE0((Impl2_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x018007BE, 3>(nChannel, g_00000001417E2500, Function_141104CE0((Impl3_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x018007BE, 4>(nChannel, g_00000001417E24D0, Function_141104CE0((Impl4_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 3>(nChannel, g_00000001417E2570, Function_141104CE0((Impl5_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 4>(nChannel, g_00000001417E2540, Function_141104CE0((Impl6_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 5>(nChannel, g_00000001417E2590, Function_141104CE0((Impl7_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 6>(nChannel, g_00000001417E25C0, Function_141104CE0((Impl8_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 10>(nChannel, g_00000001417E25B0, Function_141104CE0((Impl9_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 11>(nChannel, g_00000001417E2580, Function_141104CE0((Impl10_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 16>(nChannel, g_00000001417E2550, Function_141104CE0((Impl11_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 17>(nChannel, g_00000001417E2560, Function_141104CE0((Impl12_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 18>(nChannel, g_00000001417E25E0, Function_141104CE0((Impl13_141104CE0*)nullptr, this));
    Subscribe_141104CE0<0x1AE52686, 19>(nChannel, g_00000001417E25D0, (const Function_141104CE0&)(const Function2_141104CE0&)Function2_141104CE0((Impl14_141104CE0*)nullptr, this));
    sub_00000001412352B0(nChannel, (const Function_1412352B0&)(const Function2_141104CE0&)Function2_141104CE0(Capture_141104CE0(this)));
}
