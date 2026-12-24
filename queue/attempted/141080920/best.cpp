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
struct EventSink_141080920
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_141080920* pSink; };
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
struct Slot_141080920
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141080920;

// The part of a held callable that doesn't depend on the message: the owner it was made for.
struct Holder_141080920 : FunctionImplBase
{
    Owner_141080920* pOwner;                // 0x08

    Holder_141080920(Owner_141080920* p) : pOwner(p) {}
};

// The callable for message 0x018007BE, 1.   0x00000001416D11D0
struct Impl1_141080920 : Holder_141080920
{
    Impl1_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108ACA0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108AC80
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108AC80
};

// The callable for message 0x018007BE, 2.   0x00000001416D14A0
struct Impl2_141080920 : Holder_141080920
{
    Impl2_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108AB80
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108AB60
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110EF40
};

// The callable for message 0x018007BE, 3.   0x00000001416D1140
struct Impl3_141080920 : Holder_141080920
{
    Impl3_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108AA90
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108AA70
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108AA70
};

// The callable for message 0x018007BE, 4.   0x00000001416D12C0
struct Impl4_141080920 : Holder_141080920
{
    Impl4_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A8D0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A890
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A890
};

// The callable for message 0x1AE52686, 3.   0x00000001416D1770
struct Impl5_141080920 : Holder_141080920
{
    Impl5_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A880
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A860
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A860
};

// The callable for message 0x1AE52686, 4.   0x00000001416D15C0
struct Impl6_141080920 : Holder_141080920
{
    Impl6_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A750
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A730
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A730
};

// The callable for message 0x1AE52686, 5.   0x00000001416D10E0
struct Impl7_141080920 : Holder_141080920
{
    Impl7_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A720
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A700
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A700
};

// The callable for message 0x1AE52686, 6.   0x00000001416D1440
struct Impl8_141080920 : Holder_141080920
{
    Impl8_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A5F0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A5D0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A5D0
};

// The callable for message 0x1AE52686, 10.   0x00000001416D1260
struct Impl9_141080920 : Holder_141080920
{
    Impl9_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A4C0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A4A0
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A4A0
};

// The callable for message 0x1AE52686, 11.   0x00000001416D18D0
struct Impl10_141080920 : Holder_141080920
{
    Impl10_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A390
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A370
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A370
};

// The callable for message 0x1AE52686, 16.   0x00000001416D13E0
struct Impl11_141080920 : Holder_141080920
{
    Impl11_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A220
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A200
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A200
};

// The callable for message 0x1AE52686, 17.   0x00000001416D17D0
struct Impl12_141080920 : Holder_141080920
{
    Impl12_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A0B0
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A090
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A090
};

// The callable for message 0x1AE52686, 18.   0x00000001416D10B0
struct Impl13_141080920 : Holder_141080920
{
    Impl13_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x000000014108A080
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x000000014108A060
    virtual void CopyTo(void* pWhere) const;   // 0x000000014108A060
};

// The callable for message 0x1AE52686, 19.   0x00000001416D1350
struct Impl14_141080920 : Holder_141080920
{
    Impl14_141080920(Owner_141080920* p) : Holder_141080920(p) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Invoke();   // 0x0000000141089F50
    virtual void GetInfo(void* pInfo) const;   // 0x000000014006C750
    virtual void MoveTo(void* pWhere);   // 0x0000000141089F30
    virtual void CopyTo(void* pWhere) const;   // 0x000000014110E310
};

// blz::function
struct Function_141080920
{
    Slot_141080920 tSlot;                   // 0x00

    Function_141080920() { tSlot.nValue = 1; }
    template <class Impl>
    Function_141080920(Impl*, Owner_141080920* pOwner)
    {
        ::new (this) Impl(pOwner);
    }
    __forceinline ~Function_141080920() { Reset(); }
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
struct Callback_141080920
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
    __forceinline Callback_141080920(const Callback_141080920& tOther)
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
struct Handler_141080920
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_141080920 tCallback;           // 0x10

    __forceinline Handler_141080920(const void* p, unsigned int service, unsigned int method, const Callback_141080920& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_141080920(int nChannel, const void* pVtbl, const Function_141080920& tCallback)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_141080920(pVtbl, nService, nMethod, (const Callback_141080920&)tCallback));
    }
}

extern const char g_00000001416F4EB0[];   // 0x00000001416F4EB0
extern const char g_00000001416F4EA0[];   // 0x00000001416F4EA0
extern const char g_00000001416F4EC0[];   // 0x00000001416F4EC0
extern const char g_00000001416F4E90[];   // 0x00000001416F4E90
extern const char g_00000001416F4F60[];   // 0x00000001416F4F60
extern const char g_00000001416F4F20[];   // 0x00000001416F4F20
extern const char g_00000001416F4F00[];   // 0x00000001416F4F00
extern const char g_00000001416F4FA0[];   // 0x00000001416F4FA0
extern const char g_00000001416F4F70[];   // 0x00000001416F4F70
extern const char g_00000001416F4F50[];   // 0x00000001416F4F50
extern const char g_00000001416F4F30[];   // 0x00000001416F4F30
extern const char g_00000001416F4F40[];   // 0x00000001416F4F40
extern const char g_00000001416F4F90[];   // 0x00000001416F4F90
extern const char g_00000001416F4F80[];   // 0x00000001416F4F80
union SmallObjectHolder;
struct Callable;
void sub_0000000140064930(SmallObjectHolder* pHolder);   // 0x0000000140064930
Callable* sub_0000000141088620(SmallObjectHolder* pHolder, void* const* ppCapture);   // 0x0000000141088620
struct Function_1411B0A40;
void sub_00000001411B0A40(unsigned int nSession, const Function_1411B0A40& tHandler);   // 0x00000001411B0A40

// What the last callable keeps: the owner.
struct Capture_141080920
{
    void* pOwner;                           // 0x00

    Capture_141080920(void* p) : pOwner(p) {}
};

// A callable whose destructor the original calls instead of inlining it.
struct Function2_141080920
{
    Slot_141080920 tSlot;                   // 0x00

    Function2_141080920() { tSlot.nValue = 1; }
    template <class Impl>
    Function2_141080920(Impl*, Owner_141080920* pOwner)
    {
        ::new (this) Impl(pOwner);
    }
    template <class T>
    __forceinline Function2_141080920(const T& tCapture)
    {
        tSlot.nValue = 1;
        sub_0000000141088620((SmallObjectHolder*)this, &tCapture.pOwner);
    }
    __forceinline ~Function2_141080920() { sub_0000000140064930((SmallObjectHolder*)this); }
};

struct Owner_141080920
{
    void sub_0000000141080920(unsigned int nChannel);
};

// 0x0000000141080920
void Owner_141080920::sub_0000000141080920(unsigned int nChannel)
{
    Subscribe_141080920<0x018007BE, 1>(nChannel, g_00000001416F4EB0, Function_141080920((Impl1_141080920*)nullptr, this));
    Subscribe_141080920<0x018007BE, 2>(nChannel, g_00000001416F4EA0, Function_141080920((Impl2_141080920*)nullptr, this));
    Subscribe_141080920<0x018007BE, 3>(nChannel, g_00000001416F4EC0, Function_141080920((Impl3_141080920*)nullptr, this));
    Subscribe_141080920<0x018007BE, 4>(nChannel, g_00000001416F4E90, Function_141080920((Impl4_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 3>(nChannel, g_00000001416F4F60, Function_141080920((Impl5_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 4>(nChannel, g_00000001416F4F20, Function_141080920((Impl6_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 5>(nChannel, g_00000001416F4F00, Function_141080920((Impl7_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 6>(nChannel, g_00000001416F4FA0, Function_141080920((Impl8_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 10>(nChannel, g_00000001416F4F70, Function_141080920((Impl9_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 11>(nChannel, g_00000001416F4F50, Function_141080920((Impl10_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 16>(nChannel, g_00000001416F4F30, Function_141080920((Impl11_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 17>(nChannel, g_00000001416F4F40, Function_141080920((Impl12_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 18>(nChannel, g_00000001416F4F90, Function_141080920((Impl13_141080920*)nullptr, this));
    Subscribe_141080920<0x1AE52686, 19>(nChannel, g_00000001416F4F80, (const Function_141080920&)(const Function2_141080920&)Function2_141080920((Impl14_141080920*)nullptr, this));
    sub_00000001411B0A40(nChannel, (const Function_1411B0A40&)(const Function2_141080920&)Function2_141080920(Capture_141080920(this)));
}
