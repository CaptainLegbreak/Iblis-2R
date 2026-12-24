// iblis: std:c++17
// Registers the methods of bgs.protocol.notification.v2.client.NotificationService and NotificationListener on a channel, then the callbacks for its messages.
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

struct Service_14109ABB0
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    __forceinline Service_14109ABB0() {}
};

struct EventSink_14109ABB0
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14109ABB0& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14109ABB0& tService);
};
struct EventSinkHolder { EventSink_14109ABB0* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_00000001417069B8[56];   // 0x00000001417069B8
extern const char g_00000001417065E0[57];   // 0x00000001417065E0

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
struct Slot_14109ABB0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Notice_14109B030;
struct Owner_14109B030;
typedef void (*Handler_14109ABB0)();

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14109ABB0
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14109B030* pOwner;                // 0x08

    BoundArgs_14109ABB0(Owner_14109B030* p) : pOwner(p) {}
};
struct Bound_14109ABB0
{
    Handler_14109ABB0 pfnHandler;                   // 0x00
    BoundArgs_14109ABB0 tArgs;              // 0x08

    Bound_14109ABB0(Handler_14109ABB0 pfn, Owner_14109B030* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14109ABB0(Bound_14109ABB0&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14109ABB0 : FunctionImplBase
{
    Bound_14109ABB0 tBound;                 // 0x08

    Holder_14109ABB0(Bound_14109ABB0&& t) : tBound(static_cast<Bound_14109ABB0&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x000000014162FAC8
template <int nMessage>
struct Impl_14109ABB0 : Holder_14109ABB0
{
    Impl_14109ABB0(Bound_14109ABB0&& t) : Holder_14109ABB0(static_cast<Bound_14109ABB0&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x00000001400C5D10
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001400C5CC0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400C5CC0
};

// blz::function
struct Function_14109ABB0
{
    Slot_14109ABB0 tSlot;                   // 0x00

    template <int nMessage>
    Function_14109ABB0(Impl_14109ABB0<nMessage>*, Handler_14109ABB0 pfnHandler, Owner_14109B030* pOwner)
    {
        ::new (this) Impl_14109ABB0<nMessage>(Bound_14109ABB0(pfnHandler, pOwner));
    }
    __forceinline ~Function_14109ABB0() { Reset(); }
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

void sub_000000014109B030();   // 0x000000014109B030
// iblis: differs a member function of Owner_14109B030 there; only its address is taken here
struct Function_1411C6FB0;
void sub_00000001411C6FB0(int nChannel, const Function_1411C6FB0& tCallback);   // 0x00000001411C6FB0

// bgs.protocol.notification.v2.client.NotificationService: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_14109ABB0(unsigned int nChannel)
{
    Service_14109ABB0 tService;
    tService.nHash = 0xF8E1EB98;
    Param2_1400648B0 tLength = { g_00000001417069B8[0] ? sizeof(g_00000001417069B8) - 1 : 0 };
    sub_00000001400648B0((String_1400357E0*)&tService.tName, g_00000001417069B8, tLength);
    tService.tMethods.Reserve(1);
    tService.tMethods.Set(1, Value_1411ECD80("SendNotification", 16, 0xF8E1EB9840000001ull, 0));
    g_0000000141DCD1E8.pSink->AddService(nChannel, 0xF8E1EB98, tService);
}

// bgs.protocol.notification.v2.client.NotificationListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register2_14109ABB0(unsigned int nChannel)
{
    Service_14109ABB0 tService;
    tService.nHash = 0x2362BECD;
    Param2_1400648B0 tLength = { g_00000001417065E0[0] ? sizeof(g_00000001417065E0) - 1 : 0 };
    sub_00000001400648B0((String_1400357E0*)&tService.tName, g_00000001417065E0, tLength);
    tService.tMethods.Reserve(1);
    tService.tMethods.Set(1, Value_1411ECD80("OnNotificationReceived", 22, 0x2362BECDC0000001ull, 1));
    g_0000000141DCD1E8.pSink->AddListener(nChannel, 0x2362BECD, tService);
}

struct Owner_14109ABB0
{
    void sub_000000014109ABB0(unsigned int nChannel);
};

// 0x000000014109ABB0
void Owner_14109ABB0::sub_000000014109ABB0(unsigned int nChannel)
{
    Register1_14109ABB0(nChannel);
    Register2_14109ABB0(nChannel);
    sub_00000001411C6FB0(nChannel, (const Function_1411C6FB0&)(const Function_14109ABB0&)Function_14109ABB0((Impl_14109ABB0<1>*)nullptr, &sub_000000014109B030, (Owner_14109B030*)this));
}
