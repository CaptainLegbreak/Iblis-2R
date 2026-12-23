// iblis: std:c++17
// Registers the methods of bgs.protocol.recent_players.v1.client.RecentPlayersListener on a channel, then the callbacks for its messages.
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

struct Service_141123690
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_141123690() {}
};

struct EventSink_141123690
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_141123690& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_141123690& tService);
};
struct EventSinkHolder { EventSink_141123690* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F4168[60];   // 0x00000001417F4168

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
struct Slot_141123690
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_141123690;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_141123690
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_141123690* pOwner;                // 0x08

    BoundArgs_141123690(Owner_141123690* p) : pOwner(p) {}
};
struct Bound_141123690
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_141123690 tArgs;              // 0x08

    Bound_141123690(void (*pfn)(), Owner_141123690* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_141123690(Bound_141123690&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_141123690 : FunctionImplBase
{
    Bound_141123690 tBound;                 // 0x08

    Holder_141123690(Bound_141123690&& t) : tBound(static_cast<Bound_141123690&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x00000001417BD8A0
template <int nMessage>
struct Impl_141123690 : Holder_141123690
{
    Impl_141123690(Bound_141123690&& t) : Holder_141123690(static_cast<Bound_141123690&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x0000000140C2FF00
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x00000001410F5400
    virtual void CopyTo(void* pWhere) const;   // 0x00000001410F5400
};

// blz::function
struct Function_141123690
{
    Slot_141123690 tSlot;                   // 0x00

    template <int nMessage>
    Function_141123690(Impl_141123690<nMessage>*, void (*pfnHandler)(), Owner_141123690* pOwner)
    {
        ::new (this) Impl_141123690<nMessage>(Bound_141123690(pfnHandler, pOwner));
    }
    __forceinline ~Function_141123690() { Reset(); }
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

void sub_00000001411240D0();   // 0x00000001411240D0
void sub_0000000141124230();   // 0x0000000141124230
void sub_00000001412B8C70(unsigned int nChannel);   // 0x00000001412B8C70
struct Function_14125E2A0;
void sub_000000014125E2A0(int nChannel, const Function_14125E2A0& tCallback);   // 0x000000014125E2A0
struct Function_14125E460;
void sub_000000014125E460(int nChannel, const Function_14125E460& tCallback);   // 0x000000014125E460

// Registers the listener on the channel with this id (inlined in the function below).
__forceinline void Register_141123690(unsigned int nChannel)
{
    Service_141123690 tService;
    tService.nHash = 0xC20832AF;
    Param2_140069E00 tLength = { g_00000001417F4168[0] ? sizeof(g_00000001417F4168) - 1 : 0 };
    sub_0000000140069E00((String_140035890*)&tService.tName, g_00000001417F4168, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(1, Value_141271720("OnRecentPlayersAdded", 20, 0xC20832AFC0000001ull, 1));
    tService.tMethods.Set(2, Value_141271720("OnRecentPlayersRemoved", 22, 0xC20832AFC0000002ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0xC20832AF, tService);
}

struct Owner_141123690
{
    void sub_0000000141123690(unsigned int nChannel);
};

// 0x0000000141123690
void Owner_141123690::sub_0000000141123690(unsigned int nChannel)
{
    Register_141123690(nChannel);
    sub_00000001412B8C70(nChannel);
    sub_000000014125E2A0(nChannel, (const Function_14125E2A0&)(const Function_141123690&)Function_141123690((Impl_141123690<1>*)nullptr, &sub_00000001411240D0, this));
    sub_000000014125E460(nChannel, (const Function_14125E460&)(const Function_141123690&)Function_141123690((Impl_141123690<2>*)nullptr, &sub_0000000141124230, this));
}
