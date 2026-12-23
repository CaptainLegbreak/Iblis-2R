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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct Service_14111F2E0
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_14111F2E0() {}
};

struct EventSink_14111F2E0
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14111F2E0& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14111F2E0& tService);
};
struct EventSinkHolder { EventSink_14111F2E0* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F3FE0[56];   // 0x00000001417F3FE0
extern const char g_00000001417F3BF8[57];   // 0x00000001417F3BF8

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
struct Slot_14111F2E0
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Notice_14111F760;
struct Owner_14111F760;
typedef void (*Handler_14111F2E0)();

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14111F2E0
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14111F760* pOwner;                // 0x08

    BoundArgs_14111F2E0(Owner_14111F760* p) : pOwner(p) {}
};
struct Bound_14111F2E0
{
    Handler_14111F2E0 pfnHandler;                   // 0x00
    BoundArgs_14111F2E0 tArgs;              // 0x08

    Bound_14111F2E0(Handler_14111F2E0 pfn, Owner_14111F760* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14111F2E0(Bound_14111F2E0&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14111F2E0 : FunctionImplBase
{
    Bound_14111F2E0 tBound;                 // 0x08

    Holder_14111F2E0(Bound_14111F2E0&& t) : tBound(static_cast<Bound_14111F2E0&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x000000014171B3A8
template <int nMessage>
struct Impl_14111F2E0 : Holder_14111F2E0
{
    Impl_14111F2E0(Bound_14111F2E0&& t) : Holder_14111F2E0(static_cast<Bound_14111F2E0&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x00000001400DD520
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001400DD4D0
    virtual void CopyTo(void* pWhere) const;   // 0x00000001400DD4D0
};

// blz::function
struct Function_14111F2E0
{
    Slot_14111F2E0 tSlot;                   // 0x00

    template <int nMessage>
    Function_14111F2E0(Impl_14111F2E0<nMessage>*, Handler_14111F2E0 pfnHandler, Owner_14111F760* pOwner)
    {
        ::new (this) Impl_14111F2E0<nMessage>(Bound_14111F2E0(pfnHandler, pOwner));
    }
    __forceinline ~Function_14111F2E0() { Reset(); }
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

void sub_000000014111F760();   // 0x000000014111F760
// iblis: differs a member function of Owner_14111F760 there; only its address is taken here
struct Function_14124B950;
void sub_000000014124B950(int nChannel, const Function_14124B950& tCallback);   // 0x000000014124B950

// bgs.protocol.notification.v2.client.NotificationService: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register1_14111F2E0(unsigned int nChannel)
{
    Service_14111F2E0 tService;
    tService.nHash = 0xF8E1EB98;
    Param2_140069E00 tLength = { g_00000001417F3FE0[0] ? sizeof(g_00000001417F3FE0) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F3FE0, tLength);
    tService.tMethods.Reserve(1);
    tService.tMethods.Set(1, Value_141271720("SendNotification", 16, 0xF8E1EB9840000001ull, 0));
    g_0000000141EBC5B8.pSink->AddService(nChannel, 0xF8E1EB98, tService);
}

// bgs.protocol.notification.v2.client.NotificationListener: registers its methods on the channel with this id (inlined in the function below).
__forceinline void Register2_14111F2E0(unsigned int nChannel)
{
    Service_14111F2E0 tService;
    tService.nHash = 0x2362BECD;
    Param2_140069E00 tLength = { g_00000001417F3BF8[0] ? sizeof(g_00000001417F3BF8) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F3BF8, tLength);
    tService.tMethods.Reserve(1);
    tService.tMethods.Set(1, Value_141271720("OnNotificationReceived", 22, 0x2362BECDC0000001ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0x2362BECD, tService);
}

struct Owner_14111F2E0
{
    void sub_000000014111F2E0(unsigned int nChannel);
};

// 0x000000014111F2E0
void Owner_14111F2E0::sub_000000014111F2E0(unsigned int nChannel)
{
    Register1_14111F2E0(nChannel);
    Register2_14111F2E0(nChannel);
    sub_000000014124B950(nChannel, (const Function_14124B950&)(const Function_14111F2E0&)Function_14111F2E0((Impl_14111F2E0<1>*)nullptr, &sub_000000014111F760, (Owner_14111F760*)this));
}
