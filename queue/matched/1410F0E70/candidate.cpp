// iblis: std:c++17
// Registers the methods of bgs.protocol.presence.v1.PresenceListener on a channel, then the callbacks for its messages.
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
struct UIntHashNode_14008B260;
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140097280(UIntHashTable_14008B260* pMap, unsigned long long nRequested);   // 0x0000000140097280
struct Map_140C0A4A0;
void sub_0000000140C0A4A0(Map_140C0A4A0* pMap);   // 0x0000000140C0A4A0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// A string with a 15-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140088E90()
    {
nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0;
    }
    __forceinline String_140088E90(const char* pText, unsigned long long nLength) { sub_000000014005CDA0((String_140035890*)this, pText, nLength); }
    __forceinline ~String_140088E90()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

// One method of a service: its name, the service's hash with the method's number, and options.
struct Value_141271720
{
    String_140088E90 tName;                 // 0x00
    unsigned long long nId;                 // 0x28
    int nOptions;                           // 0x30

    __forceinline Value_141271720(const char* pText, unsigned long long nLength, unsigned long long id, int options) : tName(pText, nLength), nId(id), nOptions(options) {}
};

struct Map_141271720 : UIntHashTable_14008B260
{
    __forceinline Map_141271720()
    {
nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f;
    }
    __forceinline ~Map_141271720() { sub_0000000140C0A4A0((Map_140C0A4A0*)this); }
    __forceinline void Reserve(unsigned long long nCount) { sub_0000000140097280(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f)); }
    Value_141271720& sub_0000000141271720(const unsigned int& nKey);   // 0x0000000141271720
    __forceinline void Set(unsigned int nKey, Value_141271720&& tMethod)
    {
        Value_141271720& tSlot = sub_0000000141271720(nKey);
        tSlot.tName.MoveFrom(tMethod.tName);
        tSlot.nId = tMethod.nId;
        tSlot.nOptions = tMethod.nOptions;
    }
};

struct Service_1410F0E70
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_1410F0E70() {}
};

struct Target_1410F8740;
struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};
struct EventSink_1410F0E70
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1410F0E70& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1410F0E70& tService);
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_1410F0E70* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F2610[42];   // 0x00000001417F2610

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
struct Slot_1410F0E70
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_1410F0E70;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_1410F0E70
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_1410F0E70* pOwner;                // 0x08

    BoundArgs_1410F0E70(Owner_1410F0E70* p) : pOwner(p) {}
};
struct Bound_1410F0E70
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_1410F0E70 tArgs;              // 0x08

    Bound_1410F0E70(void (*pfn)(), Owner_1410F0E70* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_1410F0E70(Bound_1410F0E70&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_1410F0E70 : FunctionImplBase
{
    Bound_1410F0E70 tBound;                 // 0x08

    Holder_1410F0E70(Bound_1410F0E70&& t) : tBound(static_cast<Bound_1410F0E70&&>(t)) {}
};

// The held callable of one message.   0x00000001417363A0
struct Impl_1410F0E70 : Holder_1410F0E70
{
    Impl_1410F0E70(Bound_1410F0E70&& t) : Holder_1410F0E70(static_cast<Bound_1410F0E70&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// The held callable of one message.   0x000000014171B3A8
struct Impl2_1410F0E70 : Holder_1410F0E70
{
    Impl2_1410F0E70(Bound_1410F0E70&& t) : Holder_1410F0E70(static_cast<Bound_1410F0E70&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001400DD4D0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400DD4D0
};

// blz::function
struct Function_1410F0E70
{
    Slot_1410F0E70 tSlot;                   // 0x00

    Function_1410F0E70(Impl_1410F0E70*, void (*pfnHandler)(), Owner_1410F0E70* pOwner)
    {
        ::new (this) Impl_1410F0E70(Bound_1410F0E70(pfnHandler, pOwner));
    }
    Function_1410F0E70(Impl2_1410F0E70*, void (*pfnHandler)(), Owner_1410F0E70* pOwner)
    {
        ::new (this) Impl2_1410F0E70(Bound_1410F0E70(pfnHandler, pOwner));
    }
    __forceinline ~Function_1410F0E70() { Reset(); }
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
struct CallableInfo_1410F0E70C
{
    CallableInfo_1410F0E70C() {}
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};

struct Callable_1410F0E70C
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual void GetInfo(CallableInfo_1410F0E70C* pInfo) const;   // 0x10
    virtual void Slot3();
    virtual void CopyTo(void* pWhere) const;   // 0x20
};

// The same callable as the handler sees it: copied through its virtual functions.
struct Callback_1410F0E70
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
        char aStorage[0x28];
    };

    const Callable_1410F0E70C* Get() const
    {
        return bHeap ? (const Callable_1410F0E70C*)(nValue & ~1ull) : (const Callable_1410F0E70C*)this;
    }
    __forceinline Callback_1410F0E70(const Callback_1410F0E70& tOther)
    {
        nValue = 1;
        const Callable_1410F0E70C* pHeld = tOther.Get();
        if (pHeld)
        {
            CallableInfo_1410F0E70C tInfo;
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

// Argument 3 of the setter is unused (the original dropped its setup); what was passed there is not known.
// The handler object that the channel's target keeps for one message.
struct Handler_1410F0E70
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_1410F0E70 tCallback;           // 0x10

    __forceinline Handler_1410F0E70(const void* p, unsigned int service, unsigned int method, const Callback_1410F0E70& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_1410F0E70(int nChannel, const void* pVtbl, const Function_1410F0E70& tCallback)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_1410F0E70(pVtbl, nService, nMethod, (const Callback_1410F0E70&)tCallback));
    }
}

extern const char g_00000001417E0B58[];   // 0x00000001417E0B58
extern const char g_00000001417E0B68[];   // 0x00000001417E0B68
void sub_00000001410F2370();   // 0x00000001410F2370
struct List_1410F26C0;
class Visitor_1410F26C0
{
public:
    void sub_00000001410F26C0(List_1410F26C0* pList);   // 0x00000001410F26C0
};
void sub_00000001412AD7E0(unsigned int nChannel);   // 0x00000001412AD7E0

// bgs.protocol.presence.v1.PresenceListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_1410F0E70(unsigned int nChannel)
{
    Service_1410F0E70 tService;
    tService.nHash = 0x890AB85F;
    Param2_140069E00 tLength = { g_00000001417F2610[0] ? sizeof(g_00000001417F2610) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F2610, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(1, Value_141271720("OnSubscribe", 11, 0x890AB85F80000001ull, 1));
    tService.tMethods.Set(2, Value_141271720("OnStateChanged", 14, 0x890AB85F80000002ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0x890AB85F, tService);
}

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
struct Owner_1410F0E70
{
    void* pUnknown0;                        // 0x00
    Context_1410EF200* pContext;            // 0x08

    int GetChannelId() const { return pContext->pSession->pAccount->nChannelId; }
    void sub_00000001410F0E70(unsigned int nChannel);
};

// 0x00000001410F0E70
void Owner_1410F0E70::sub_00000001410F0E70(unsigned int nChannel)
{
    sub_00000001412AD7E0(nChannel);
    Register1_1410F0E70(nChannel);
    Subscribe_1410F0E70<0x890AB85F, 1>(GetChannelId(), g_00000001417E0B58, Function_1410F0E70((Impl_1410F0E70*)nullptr, &sub_00000001410F2370, this));
    void (Visitor_1410F26C0::*pfnVisit)(List_1410F26C0*) = &Visitor_1410F26C0::sub_00000001410F26C0;
    Subscribe_1410F0E70<0x890AB85F, 2>(GetChannelId(), g_00000001417E0B68, Function_1410F0E70((Impl2_1410F0E70*)nullptr, *(void (**)())&pfnVisit, this));
}
