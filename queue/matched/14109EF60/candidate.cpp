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

struct Service_14109EF60
{
    unsigned int nHash;                     // 0x00
    String_14007A040 tName;                 // 0x08
    Map_1411ECD80 tMethods;                 // 0x30

    __forceinline Service_14109EF60() {}
};

struct EventSink_14109EF60
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_14109EF60& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_14109EF60& tService);
};
struct EventSinkHolder { EventSink_14109EF60* pSink; };
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern const char g_0000000141706B40[60];   // 0x0000000141706B40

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
struct Slot_14109EF60
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_14109EF60;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_14109EF60
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_14109EF60* pOwner;                // 0x08

    BoundArgs_14109EF60(Owner_14109EF60* p) : pOwner(p) {}
};
struct Bound_14109EF60
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_14109EF60 tArgs;              // 0x08

    Bound_14109EF60(void (*pfn)(), Owner_14109EF60* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_14109EF60(Bound_14109EF60&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_14109EF60 : FunctionImplBase
{
    Bound_14109EF60 tBound;                 // 0x08

    Holder_14109EF60(Bound_14109EF60&& t) : tBound(static_cast<Bound_14109EF60&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x00000001416A0E80
template <int nMessage>
struct Impl_14109EF60 : Holder_14109EF60
{
    Impl_14109EF60(Bound_14109EF60&& t) : Holder_14109EF60(static_cast<Bound_14109EF60&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F160
    virtual void Invoke();   // 0x0000000140BB4FA0
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400C5CF0
    virtual void MoveTo(void* pWhere);   // 0x00000001410F5400
    virtual void CopyTo(void* pWhere) const;   // 0x00000001410F5400
};

// blz::function
struct Function_14109EF60
{
    Slot_14109EF60 tSlot;                   // 0x00

    template <int nMessage>
    Function_14109EF60(Impl_14109EF60<nMessage>*, void (*pfnHandler)(), Owner_14109EF60* pOwner)
    {
        ::new (this) Impl_14109EF60<nMessage>(Bound_14109EF60(pfnHandler, pOwner));
    }
    __forceinline ~Function_14109EF60() { Reset(); }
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

void sub_000000014109F9A0();   // 0x000000014109F9A0
void sub_000000014109FB00();   // 0x000000014109FB00
void sub_0000000141234120(unsigned int nChannel);   // 0x0000000141234120
struct Function_1411D9900;
void sub_00000001411D9900(int nChannel, const Function_1411D9900& tCallback);   // 0x00000001411D9900
struct Function_1411D9AC0;
void sub_00000001411D9AC0(int nChannel, const Function_1411D9AC0& tCallback);   // 0x00000001411D9AC0

// Registers the listener on the channel with this id (inlined in the function below).
__forceinline void Register_14109EF60(unsigned int nChannel)
{
    Service_14109EF60 tService;
    tService.nHash = 0xC20832AF;
    Param2_1400648B0 tLength = { g_0000000141706B40[0] ? sizeof(g_0000000141706B40) - 1 : 0 };
    sub_00000001400648B0((String_1400357E0*)&tService.tName, g_0000000141706B40, tLength);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(1, Value_1411ECD80("OnRecentPlayersAdded", 20, 0xC20832AFC0000001ull, 1));
    tService.tMethods.Set(2, Value_1411ECD80("OnRecentPlayersRemoved", 22, 0xC20832AFC0000002ull, 1));
    g_0000000141DCD1E8.pSink->AddListener(nChannel, 0xC20832AF, tService);
}

struct Owner_14109EF60
{
    void sub_000000014109EF60(unsigned int nChannel);
};

// 0x000000014109EF60
void Owner_14109EF60::sub_000000014109EF60(unsigned int nChannel)
{
    Register_14109EF60(nChannel);
    sub_0000000141234120(nChannel);
    sub_00000001411D9900(nChannel, (const Function_1411D9900&)(const Function_14109EF60&)Function_14109EF60((Impl_14109EF60<1>*)nullptr, &sub_000000014109F9A0, this));
    sub_00000001411D9AC0(nChannel, (const Function_1411D9AC0&)(const Function_14109EF60&)Function_14109EF60((Impl_14109EF60<2>*)nullptr, &sub_000000014109FB00, this));
}
