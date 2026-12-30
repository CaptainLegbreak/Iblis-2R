// iblis: std:c++17
// Creates the service that checks a signed message against a certificate and a public key, and keeps it: makes a shared holder, moves the new service into it and queues a record that refers to the holder.
// Returns the service.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

extern void* g_0000000141709860[];   // 0x0000000141709860

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_14128DA80
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_14128DA80()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_14128DA80(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_14128DA80(Slot_14128DA80&& tOther) { nValue = 1; sub_000000014007FF80(&nValue, &tOther.nValue); }
    ~Slot_14128DA80()
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Slot_14128DA80& operator=(Slot_14128DA80&& tOther)
    {
        IPayload_14007FF80* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
        sub_000000014007FF80(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (sub_000000014128DA80, inlined here)
__forceinline Slot_14128DA80 MakeCallback()
{
    Slot_14128DA80 tSlot;
    tSlot = Slot_14128DA80();
    if (!tSlot.Get())
        return Slot_14128DA80(g_0000000141709860);
    return static_cast<Slot_14128DA80&&>(tSlot);
}

class __declspec(novtable) RefCount_14128D6C0
{
public:
    RefCount_14128D6C0() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* void_vtable(); // 0x0000000140078600
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

// A shared reference: the object and its control block.
template <class T> struct SharedRef
{
    T* pObject;                       // 0x00
    RefCount_14128D6C0* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_14128D6C0* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_14128D6C0* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

extern const char g_0000000141711580[];   // 0x0000000141711580
extern const char g_000000014170E080[];   // 0x000000014170E080
extern const char g_00000001417113B0[];   // 0x00000001417113B0
// The engine's string: a view and a capacity whose top bit says that the text lies in the object.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    // the terminator is written through the pointer just set, which decides the order of the four stores
    String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    ~String_1400357E0();   // 0x000000014005CC00
};
struct Range_1412D99E0
{
    const String_1400357E0* pFirst;         // 0x00
    const String_1400357E0* pLast;          // 0x08
};
struct Strings_1412D99E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Strings_1412D99E0(const Range_1412D99E0& tRange);   // 0x00000001412D99E0
};
struct Service_14128BC80
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 t08;                   // 0x08
    String_1400357E0 t30;                   // 0x30
    Strings_1412D99E0 t58;                  // 0x58

    Service_14128BC80();
};
struct OneString_14128BC80
{
    String_1400357E0 a[1];
    Range_1412D99E0 All() const { return Range_1412D99E0{ a, a + 1 }; }
};
__forceinline Service_14128BC80::Service_14128BC80()
    : pVtbl(g_0000000141711580), t30(g_000000014170E080, 0x3325), t58(OneString_14128BC80{ { String_1400357E0(g_00000001417113B0, 0x1CC) } }.All())
{
}
// The service's control block; its Destroy calls the service's own.
struct ServiceCount_14128BC80 : RefCount_14128D6C0
{
    union { Service_14128BC80 tObject; };         // 0x10

    __forceinline ServiceCount_14128BC80() : tObject() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_14128D6C0
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014006E660
    void Destroy() override;   // 0x00000001400785F0
    void DeleteThis() override;   // 0x00000001400785D0
    
};
template <class T, class R = RefCountObject<T>, class... A> __forceinline SharedRef<T> MakeShared(A&... a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(R), 0x10);
    R* pRep;
    if (!pMemory)
        pRep = nullptr;
    else
        pRep = new (pMemory) R(a...);
    SharedRef<T> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}

extern const char g_0000000141709820[];   // 0x0000000141709820
struct Holder_14128BC80
{
    const void* pVtbl;                        // 0x00
    SharedRef<Service_14128BC80> tService;    // 0x08

    Holder_14128BC80() : pVtbl(g_0000000141709820) {}
};

struct Text_14128D760
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_14128D760(const Text_14128D760&);
    ~Text_14128D760() {}
};
Text_14128D760 sub_000000014128D760();   // 0x000000014128D760

struct ObjectRef_14128BC80
{
    Holder_14128BC80* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_14128BC80(const SharedRef<Holder_14128BC80>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_14128D6C0
{
    Text_14128D760 tText;                     // 0x00
    Slot_14128DA80 tCallback;                 // 0x28
    ObjectRef_14128BC80 tHolder;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<Holder_14128BC80>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback()), tHolder(o), nState(0) {}
    ~Owner_14128D6C0();   // 0x000000014128D6C0
};

struct Entry_14128D920;
struct Vector_14128D920
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    Entry_14128D920& EmplaceBack(const Entry_14128D920& tValue);   // 0x000000014128D920
};

struct Registry_14128BC80
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Service_14128BC80* sub_000000014128BC80();
};

// 0x000000014128BC80
Service_14128BC80* Registry_14128BC80::sub_000000014128BC80()
{
    SharedRef<Holder_14128BC80> tHolder = MakeShared<Holder_14128BC80>();
    tHolder.pObject->tService = MakeShared<Service_14128BC80, ServiceCount_14128BC80>();
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tHolder))));
    return tHolder.pObject->tService.pObject;
}
