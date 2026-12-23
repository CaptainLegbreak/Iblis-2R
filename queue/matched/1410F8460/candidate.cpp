// iblis: std:c++17
// Registers the methods of bgs.protocol.block_list.v1.client.BlockListListener on a channel, then the callbacks for its messages.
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

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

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

struct Service_1410F8460
{
    unsigned int nHash;                     // 0x00
    String_140088E90 tName;                 // 0x08
    Map_141271720 tMethods;                 // 0x30

    __forceinline Service_1410F8460() {}
};

struct EventSink_1410F8460
{
    virtual void AddListener(unsigned int nChannel, unsigned int nHash, const Service_1410F8460& tService);
    virtual void AddService(unsigned int nChannel, unsigned int nHash, const Service_1410F8460& tService);
};
struct EventSinkHolder { EventSink_1410F8460* pSink; };
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern const char g_00000001417F2BE8[52];   // 0x00000001417F2BE8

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
struct Slot_1410F8460
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get()
    {
        return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
};

struct Owner_1410F8460;

// The placeholder of the handler's argument and the owner, in the order std::tuple stores them.
struct BoundArgs_1410F8460
{
    struct Placeholder {} tFirst;           // 0x00
    Owner_1410F8460* pOwner;                // 0x08

    BoundArgs_1410F8460(Owner_1410F8460* p) : pOwner(p) {}
};
struct Bound_1410F8460
{
    void (*pfnHandler)();                   // 0x00
    BoundArgs_1410F8460 tArgs;              // 0x08

    Bound_1410F8460(void (*pfn)(), Owner_1410F8460* p) : pfnHandler(pfn), tArgs(p) {}
    Bound_1410F8460(Bound_1410F8460&& t) : pfnHandler(t.pfnHandler), tArgs(t.tArgs) {}
};

// The part of a held callable that doesn't depend on the message: the bound call itself.
struct Holder_1410F8460 : FunctionImplBase
{
    Bound_1410F8460 tBound;                 // 0x08

    Holder_1410F8460(Bound_1410F8460&& t) : tBound(static_cast<Bound_1410F8460&&>(t)) {}
};

// The held callable; one class for each message, with equal virtual tables.   0x000000014178E370
template <int nMessage>
struct Impl_1410F8460 : Holder_1410F8460
{
    Impl_1410F8460(Bound_1410F8460&& t) : Holder_1410F8460(static_cast<Bound_1410F8460&&>(t)) {}
    virtual void Destroy(int nFlags);   // 0x000000014005F380
    virtual void Invoke();   // 0x0000000140C2FF00
    virtual void GetInfo(void* pInfo) const;   // 0x00000001400DD500
    virtual void MoveTo(void* pWhere);   // 0x0000000140C2FED0
    virtual void CopyTo(void* pWhere) const;   // 0x0000000140C2FED0
};

// blz::function
struct Function_1410F8460
{
    Slot_1410F8460 tSlot;                   // 0x00

    template <int nMessage>
    Function_1410F8460(Impl_1410F8460<nMessage>*, void (*pfnHandler)(), Owner_1410F8460* pOwner)
    {
        ::new (this) Impl_1410F8460<nMessage>(Bound_1410F8460(pfnHandler, pOwner));
    }
    __forceinline ~Function_1410F8460() { Reset(); }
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

struct Owner_1410F8E40;
struct List_1410F91A0;
void sub_00000001410F91A0(Owner_1410F8E40* pOwner, List_1410F91A0* pList);   // 0x00000001410F91A0
struct Owner_1410F9220;
struct List_1410F9220;
void sub_00000001410F9220(Owner_1410F9220* pOwner, List_1410F9220* pList);   // 0x00000001410F9220
void sub_00000001412B09B0(unsigned int nChannel);   // 0x00000001412B09B0
struct Function_141228470;
void sub_0000000141228470(int nChannel, const Function_141228470& tCallback);   // 0x0000000141228470
struct Function_141228630;
void sub_0000000141228630(int nChannel, const Function_141228630& tCallback);   // 0x0000000141228630

// Registers the listener on the channel with this id (inlined in the function below).
__forceinline void Register_1410F8460(unsigned int nChannel)
{
    Service_1410F8460 tService;
    tService.nHash = 0xB5DD8A75;
    ((String_140035890*)&tService.tName)->assign(g_00000001417F2BE8, g_00000001417F2BE8[0] ? sizeof(g_00000001417F2BE8) - 1 : 0);
    tService.tMethods.Reserve(2);
    tService.tMethods.Set(1, Value_141271720("OnBlockedPlayerAdded", 20, 0xB5DD8A75C0000001ull, 1));
    tService.tMethods.Set(2, Value_141271720("OnBlockedPlayerRemoved", 22, 0xB5DD8A75C0000002ull, 1));
    g_0000000141EBC5B8.pSink->AddListener(nChannel, 0xB5DD8A75, tService);
}

struct Owner_1410F8460
{
    void sub_00000001410F8460(unsigned int nChannel);
};

// 0x00000001410F8460
void Owner_1410F8460::sub_00000001410F8460(unsigned int nChannel)
{
    Register_1410F8460(nChannel);
    sub_00000001412B09B0(nChannel);
    sub_0000000141228470(nChannel, (const Function_141228470&)(const Function_1410F8460&)Function_1410F8460((Impl_1410F8460<1>*)nullptr, (void (*)())&sub_00000001410F91A0, this));
    sub_0000000141228630(nChannel, (const Function_141228630&)(const Function_1410F8460&)Function_1410F8460((Impl_1410F8460<2>*)nullptr, (void (*)())&sub_00000001410F9220, this));
}
