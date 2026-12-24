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
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount);   // 0x00000001400648B0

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

struct Service_1410B7B10
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    __forceinline Service_1410B7B10() {}
};

struct Target_1410743A0;
struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};
struct EventSink_1410B7B10
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1410B7B10& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1410B7B10& tService);
    virtual Channel_1410743A0* GetChannel(int nChannel);   // 0x10
};
struct EventSinkHolder { EventSink_1410B7B10* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141708670[44];   // 0x0000000141708670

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
struct Slot_1410B7B10
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_1410B7B10;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_1410B7B10
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_1410B7B10* pOwner;                // 0x08

    BoundArgs_1410B7B10(Owner_1410B7B10* p) : pOwner(p) {}
};
struct Bound_1410B7B10
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_1410B7B10 tArgs;              // 0x08

    Bound_1410B7B10(void (*pfn)(), Owner_1410B7B10* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_1410B7B10(Bound_1410B7B10&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_1410B7B10 : FunctionImplBase
{
    Bound_1410B7B10 tBound;                 // 0x08

    Holder_1410B7B10(Bound_1410B7B10&& t) : tBound(static_cast<Bound_1410B7B10&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x000000014162FAC8
template <int nMessage>
struct Impl_1410B7B10 : Holder_1410B7B10
{
    Impl_1410B7B10(Bound_1410B7B10&& t) : Holder_1410B7B10(static_cast<Bound_1410B7B10&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001400C5CC0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400C5CC0
};

// blz::function
struct Function_1410B7B10
{
    Slot_1410B7B10 tSlot;                   // 0x00

    template <int nMessage>
    Function_1410B7B10(Impl_1410B7B10<nMessage>*, void (*pfnHandler)(), Owner_1410B7B10* pOwner)
    {
        ::new (this) Impl_1410B7B10<nMessage>(Bound_1410B7B10(pfnHandler, pOwner));
    }
    __forceinline ~Function_1410B7B10() { Reset(); }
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

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// The handler object that the channel's target keeps for one message.
struct Handler_1410B7B10
{
    const void* pVtbl;                      // 0x00
    unsigned int nService;                  // 0x08
    unsigned int nMethod;                   // 0x0C
    unsigned long long aCallback[5];        // 0x10

    __forceinline Handler_1410B7B10(const void* p, unsigned int service, unsigned int method, Function_1410B7B10& tCallback) : pVtbl(p), nService(service), nMethod(method)
    {
        aCallback[0] = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)aCallback, (Storage_14006E5A0*)&tCallback);
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocFrom(GetAllocator(), nSize, 0x10); }
};

template <unsigned int nService, unsigned int nMethod>
__forceinline void Subscribe_1410B7B10(int nChannel, const void* pVtbl, Function_1410B7B10&& tCallback)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, ((unsigned long long)nService << 32) | 0x80000000u | nMethod, pTarget, new Handler_1410B7B10(pVtbl, nService, nMethod, tCallback));
    }
}

extern const char g_00000001416FFA00[];   // 0x00000001416FFA00
extern const char g_00000001416FF9F0[];   // 0x00000001416FF9F0
extern const char g_00000001416FFA10[];   // 0x00000001416FFA10
extern const char g_00000001416FFA50[];   // 0x00000001416FFA50
struct SlotArray_00000001410B8370;
void sub_00000001410B8370(SlotArray_00000001410B8370* pArray, void* pArg);   // 0x00000001410B8370
struct Owner_1410B8400;
struct Visitor_1410B8400;
void sub_00000001410B8400(Owner_1410B8400* pThis, Visitor_1410B8400* pVisitor);   // 0x00000001410B8400
void sub_00000001410B8490();   // 0x00000001410B8490
struct Owner_1410B86D0;
struct Visitor_1410B86D0;
void sub_00000001410B86D0(Owner_1410B86D0* pThis, Visitor_1410B86D0* pVisitor);   // 0x00000001410B86D0
void sub_000000014123DB00(unsigned int nChannel);   // 0x000000014123DB00
void sub_000000014123C450(unsigned int nChannel);   // 0x000000014123C450

// bgs.protocol.challenge.v1.ChallengeListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_1410B7B10(unsigned int nChannel)
{
    Service_1410B7B10 tService;
    tService.nHash = 0xBBDA171F;
    Param2_1400648B0 tLength = { g_0000000141708670[0] ? sizeof(g_0000000141708670) - 1 : 0 };
    sub_00000001400648B0((String_1400357E0*)&tService.tName, g_0000000141708670, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(3, Value_1411ECD80("OnExternalChallenge", 19, 0xBBDA171F80000003ull, 1));
    tService.tMethods.Set(4, Value_1411ECD80("OnExternalChallengeResult", 25, 0xBBDA171F80000004ull, 1));
    g_0000000141DCD1E8.pSink->AddListener(nChannel, 0xBBDA171F, tService);
}

struct Owner_1410B7B10
{
    void sub_00000001410B7B10(unsigned int nChannel);
};

// 0x00000001410B7B10
void Owner_1410B7B10::sub_00000001410B7B10(unsigned int nChannel)
{
    sub_000000014123DB00(nChannel);
    sub_000000014123C450(nChannel);
    Register1_1410B7B10(nChannel);
    Subscribe_1410B7B10<0x71240E35, 12>(nChannel, g_00000001416FFA00, Function_1410B7B10((Impl_1410B7B10<1>*)nullptr, (void (*)())&sub_00000001410B8370, this));
    Subscribe_1410B7B10<0x71240E35, 10>(nChannel, g_00000001416FF9F0, Function_1410B7B10((Impl_1410B7B10<2>*)nullptr, (void (*)())&sub_00000001410B8400, this));
    Subscribe_1410B7B10<0x71240E35, 5>(nChannel, g_00000001416FFA10, Function_1410B7B10((Impl_1410B7B10<3>*)nullptr, (void (*)())&sub_00000001410B8490, this));
    Subscribe_1410B7B10<0xBBDA171F, 3>(nChannel, g_00000001416FFA50, Function_1410B7B10((Impl_1410B7B10<4>*)nullptr, (void (*)())&sub_00000001410B86D0, this));
}
