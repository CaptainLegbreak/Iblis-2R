// iblis: std:c++17
// Registers the methods of bgs.protocol.challenge.v1.ChallengeListener on a channel, then the callbacks for its messages.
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

struct Service_14113C150
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_14113C150() {}
};

struct Target_1410F8740;
struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};
struct EventSink_14113C150
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14113C150& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14113C150& tService);
    virtual Channel_1410F8740* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_14113C150* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F5C80[44];   // 0x00000001417F5C80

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
struct Slot_14113C150
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_14113C150;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14113C150
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14113C150* pOwner;                // 0x08

    BoundArgs_14113C150(Owner_14113C150* p) : pOwner(p) {}
};
struct Bound_14113C150
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_14113C150 tArgs;              // 0x08

    Bound_14113C150(void (*pfn)(), Owner_14113C150* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14113C150(Bound_14113C150&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14113C150 : FunctionImplBase
{
    Bound_14113C150 tBound;                 // 0x08

    Holder_14113C150(Bound_14113C150&& t) : tBound(static_cast<Bound_14113C150&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x00000001417363A0
template <int nMessage>
struct Impl_14113C150 : Holder_14113C150
{
    Impl_14113C150(Bound_14113C150&& t) : Holder_14113C150(static_cast<Bound_14113C150&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001404D5C50
    virtual void CopyTo(void* pWhere) const;   // 0x00000001404D5C50
};

// blz::function
struct Function_14113C150
{
    Slot_14113C150 tSlot;                   // 0x00

    template <int nMessage>
    Function_14113C150(Impl_14113C150<nMessage>*, void (*pfnHandler)(), Owner_14113C150* pOwner)
    {
        ::new (this) Impl_14113C150<nMessage>(Bound_14113C150(pfnHandler, pOwner));
    }
    __forceinline ~Function_14113C150() { Reset(); }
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

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

// The handler object that the channel's target keeps for one message.
struct Handler_14113C150
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    unsigned long long aCallback[5];        // 0x10

    __forceinline Handler_14113C150(const void* p, unsigned int service, unsigned int method, Function_14113C150& tCallback) : pVtbl(p), nService(service), nMethod(method)
    {
        aCallback[0] = 1;
        sub_00000001400781C0((Storage_1400781C0*)aCallback, (Storage_1400781C0*)&tCallback);
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_14113C150(int nChannel, const void* pVtbl, Function_14113C150&& tCallback)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_14113C150(pVtbl, nService, nMethod, tCallback));
    }
}

extern const char g_00000001417ED020[];   // 0x00000001417ED020
extern const char g_00000001417ED010[];   // 0x00000001417ED010
extern const char g_00000001417ED030[];   // 0x00000001417ED030
extern const char g_00000001417ED070[];   // 0x00000001417ED070
struct SlotArray_000000014113C9B0;
void sub_000000014113C9B0(SlotArray_000000014113C9B0* pArray, void* pArg);   // 0x000000014113C9B0
struct Owner_14113CA40;
struct Visitor_14113CA40;
void sub_000000014113CA40(Owner_14113CA40* pThis, Visitor_14113CA40* pVisitor);   // 0x000000014113CA40
void sub_000000014113CAD0();   // 0x000000014113CAD0
struct Owner_14113CD10;
struct Visitor_14113CD10;
void sub_000000014113CD10(Owner_14113CD10* pThis, Visitor_14113CD10* pVisitor);   // 0x000000014113CD10
void sub_00000001412C2650(unsigned int nChannel);   // 0x00000001412C2650
void sub_00000001412C0FA0(unsigned int nChannel);   // 0x00000001412C0FA0

// bgs.protocol.challenge.v1.ChallengeListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_14113C150(unsigned int nChannel)
{
    Service_14113C150 tService;
    tService.nHash = 0xBBDA171F;
    Param2_140069E00 tLength = { g_00000001417F5C80[0] ? sizeof(g_00000001417F5C80) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F5C80, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(3, Value_141271720("OnExternalChallenge", 19, 0xBBDA171F80000003ull, 1));
    tService.tMethods.Set(4, Value_141271720("OnExternalChallengeResult", 25, 0xBBDA171F80000004ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0xBBDA171F, tService);
}

struct Owner_14113C150
{
    void sub_000000014113C150(unsigned int nChannel);
};

// 0x000000014113C150
void Owner_14113C150::sub_000000014113C150(unsigned int nChannel)
{
    sub_00000001412C2650(nChannel);
    sub_00000001412C0FA0(nChannel);
    Register1_14113C150(nChannel);
    Subscribe_14113C150<0x71240E35, 12>(nChannel, g_00000001417ED020, Function_14113C150((Impl_14113C150<1>*)nullptr, (void (*)())&sub_000000014113C9B0, this));
    Subscribe_14113C150<0x71240E35, 10>(nChannel, g_00000001417ED010, Function_14113C150((Impl_14113C150<2>*)nullptr, (void (*)())&sub_000000014113CA40, this));
    Subscribe_14113C150<0x71240E35, 5>(nChannel, g_00000001417ED030, Function_14113C150((Impl_14113C150<3>*)nullptr, (void (*)())&sub_000000014113CAD0, this));
    Subscribe_14113C150<0xBBDA171F, 3>(nChannel, g_00000001417ED070, Function_14113C150((Impl_14113C150<4>*)nullptr, (void (*)())&sub_000000014113CD10, this));
}
