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
struct UIntHashNode_14007C1C0;
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140086C30(UIntHashTable_14007C1C0* pMap, unsigned long long nRequested);   // 0x0000000140086C30
struct Map_140B8F7D0;
void sub_0000000140B8F7D0(Map_140B8F7D0* pMap);   // 0x0000000140B8F7D0

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* assign(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0
// iblis: differs the length is passed in a struct of its own, which keeps its register

// A string with a 15-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_14007A040()
    {
nSize = 0; pData = aBuffer; nCapacity = 15; bLocal = 1; pData[0] = 0;
    }
    __forceinline String_14007A040(const char* pText, unsigned long long nLength) { sub_000000014005CDB0((String_1400357E0*)this, pText, nLength); }
    __forceinline ~String_14007A040()
    {
        if (!bLocal)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

// One method of a service: its name, the service's hash with the method's number, and options.
struct Value_1411ECD80
{
    String_14007A040 tName;                 // 0x00
    unsigned long long nId;                 // 0x28
    int nOptions;                           // 0x30

    __forceinline Value_1411ECD80(const char* pText, unsigned long long nLength, unsigned long long id, int options) : tName(pText, nLength), nId(id), nOptions(options) {}
};

struct Map_1411ECD80 : UIntHashTable_14007C1C0
{
    __forceinline Map_1411ECD80()
    {
nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f;
    }
    __forceinline ~Map_1411ECD80() { sub_0000000140B8F7D0((Map_140B8F7D0*)this); }
    __forceinline void Reserve(unsigned long long nCount) { sub_0000000140086C30(this, (unsigned long long)((float)nCount / fMaxLoadFactor + 0.5f)); }
    Value_1411ECD80& sub_00000001411ECD80(const unsigned int& nKey);   // 0x00000001411ECD80
    __forceinline void Set(unsigned int nKey, Value_1411ECD80&& tMethod)
    {
        Value_1411ECD80& tSlot = sub_00000001411ECD80(nKey);
        tSlot.tName.MoveFrom(tMethod.tName);
        tSlot.nId = tMethod.nId;
        tSlot.nOptions = tMethod.nOptions;
    }
};

struct Service_14106CB90
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    __forceinline Service_14106CB90() {}
};

struct Target_1410743A0;
struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};
struct EventSink_14106CB90
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14106CB90& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14106CB90& tService);
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_14106CB90* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141704FE0[42];   // 0x0000000141704FE0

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
struct Slot_14106CB90
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_14106CB90;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14106CB90
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14106CB90* pOwner;                // 0x08

    BoundArgs_14106CB90(Owner_14106CB90* p) : pOwner(p) {}
};
struct Bound_14106CB90
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_14106CB90 tArgs;              // 0x08

    Bound_14106CB90(void (*pfn)(), Owner_14106CB90* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14106CB90(Bound_14106CB90&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14106CB90 : FunctionImplBase
{
    Bound_14106CB90 tBound;                 // 0x08

    Holder_14106CB90(Bound_14106CB90&& t) : tBound(static_cast<Bound_14106CB90&&>(t)) {}
};

// The held callable of one message.   0x000000014162FAC8
struct Impl_14106CB90 : Holder_14106CB90
{
    Impl_14106CB90(Bound_14106CB90&& t) : Holder_14106CB90(static_cast<Bound_14106CB90&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001400C5CC0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400C5CC0
};

// The held callable of one message.   0x000000014162FAC8
struct Impl2_14106CB90 : Holder_14106CB90
{
    Impl2_14106CB90(Bound_14106CB90&& t) : Holder_14106CB90(static_cast<Bound_14106CB90&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001400C5CC0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400C5CC0
};

// blz::function
struct Function_14106CB90
{
    Slot_14106CB90 tSlot;                   // 0x00

    Function_14106CB90(Impl_14106CB90*, void (*pfnHandler)(), Owner_14106CB90* pOwner)
    {
        ::new (this) Impl_14106CB90(Bound_14106CB90(pfnHandler, pOwner));
    }
    Function_14106CB90(Impl2_14106CB90*, void (*pfnHandler)(), Owner_14106CB90* pOwner)
    {
        ::new (this) Impl2_14106CB90(Bound_14106CB90(pfnHandler, pOwner));
    }
    __forceinline ~Function_14106CB90() { Reset(); }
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
struct Callback_14106CB90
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
    __forceinline Callback_14106CB90(const Callback_14106CB90& tOther)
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
struct Handler_14106CB90
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    Callback_14106CB90 tCallback;           // 0x10

    __forceinline Handler_14106CB90(const void* p, unsigned int service, unsigned int method, const Callback_14106CB90& tCallback_) : pVtbl(p), nService(service), nMethod(method), tCallback(tCallback_) {}
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_14106CB90(int nChannel, const void* pVtbl, const Function_14106CB90& tCallback)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, nullptr, new Handler_14106CB90(pVtbl, nService, nMethod, (const Callback_14106CB90&)tCallback));
    }
}

extern const char g_00000001416F3520[];   // 0x00000001416F3520
extern const char g_00000001416F3530[];   // 0x00000001416F3530
void sub_000000014106E090();   // 0x000000014106E090
struct List_14106E3E0;
class Visitor_14106E3E0
{
public:
    void sub_000000014106E3E0(List_14106E3E0* pList);   // 0x000000014106E3E0
};
void sub_0000000141228C90(unsigned int nChannel);   // 0x0000000141228C90

// bgs.protocol.presence.v1.PresenceListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_14106CB90(unsigned int nChannel)
{
    Service_14106CB90 tService;
    tService.nHash = 0x890AB85F;
    Param2_1400648B0 tLength = { g_0000000141704FE0[0] ? sizeof(g_0000000141704FE0) - 1 : 0 };
    assign((String_1400357E0*)&tService.tName, g_0000000141704FE0, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(1, Value_1411ECD80("OnSubscribe", 11, 0x890AB85F80000001ull, 1));
    tService.tMethods.Set(2, Value_1411ECD80("OnStateChanged", 14, 0x890AB85F80000002ull, 1));
    g_0000000141DCD1E8.pSink->AddListener(nChannel, 0x890AB85F, tService);
}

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
struct Owner_14106CB90
{
    void* pUnknown0;                        // 0x00
    Context_14106AF20* pContext;            // 0x08

    int GetChannelId() const { return pContext->pSession->pAccount->nChannelId; }
    void sub_000000014106CB90(unsigned int nChannel);
};

// 0x000000014106CB90
void Owner_14106CB90::sub_000000014106CB90(unsigned int nChannel)
{
    sub_0000000141228C90(nChannel);
    Register1_14106CB90(nChannel);
    Subscribe_14106CB90<0x890AB85F, 1>(GetChannelId(), g_00000001416F3520, Function_14106CB90((Impl_14106CB90*)nullptr, &sub_000000014106E090, this));
    void (Visitor_14106E3E0::*pfnVisit)(List_14106E3E0*) = &Visitor_14106E3E0::sub_000000014106E3E0;
    Subscribe_14106CB90<0x890AB85F, 2>(GetChannelId(), g_00000001416F3530, Function_14106CB90((Impl2_14106CB90*)nullptr, *(void (**)())&pfnVisit, this));
}
