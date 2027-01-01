// 0x000000014128E560  builds a listener state with its shared handler and queues a record that refers to it weakly
// iblis: std:c++17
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
    virtual void* void_vtable();   // 0x0000000140078600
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
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    void Take(SharedRef&& o)
    {
        RefCount_14128D6C0* const pOld = pRefCount;
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        o.pObject = nullptr;
        o.pRefCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    SharedRef& operator=(SharedRef&& o)
    {
        SharedRef(static_cast<SharedRef&&>(o)).Swap(*this);
        return *this;
    }
};

template <class Block, class T, class... A> __forceinline SharedRef<T> MakeShared(A&... a)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Block), 0x10);
    Block* pRep;
    if (!pMemory)
        pRep = nullptr;
    else
        pRep = new (pMemory) Block(a...);
    SharedRef<T> tResult;
    tResult.pObject = &pRep->tObject;
    tResult.pRefCount = reinterpret_cast<RefCount_14128D6C0*>(pRep);
    return tResult;
}

struct Context_14128E560 { void* p00; void* p08; };

void sub_00000001412EBAE0(void* pThis, void* p2, void* p3, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11);   // 0x00000001412EBAE0

struct Handler_14128E560
{
    char aData[0x428];            // 0x00

    Handler_14128E560(Context_14128E560* p2, void* p3, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11)
    {
        sub_00000001412EBAE0(this, &p2->p08, p3, p4, p5, p6, p7, p8, p9, p10, p11);
    }
};

// The handler's control block, whose Destroy is a body of its own.
struct HandlerBlock_14128E560 : RefCount_14128D6C0
{
    union { Handler_14128E560 tObject; };         // 0x10

    template <class... A> HandlerBlock_14128E560(A&... a) : tObject(a...) {}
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

extern const char g_0000000141709820[];   // 0x0000000141709820
struct State_14128E560
{
    const void* pVtbl;                        // 0x00
    SharedRef<Handler_14128E560> tHandler;    // 0x08

    void Set(SharedRef<Handler_14128E560>&& t) { tHandler = static_cast<SharedRef<Handler_14128E560>&&>(t); }
    State_14128E560() : pVtbl(g_0000000141709820) {}
};

static __forceinline void Assign(SharedRef<Handler_14128E560>& r, SharedRef<Handler_14128E560>&& t) { r = static_cast<SharedRef<Handler_14128E560>&&>(t); }
static __forceinline void Assign(SharedRef<State_14128E560>& r, SharedRef<Handler_14128E560>&& t) { r.pObject->tHandler = static_cast<SharedRef<Handler_14128E560>&&>(t); }
static __forceinline void Assign2(State_14128E560* p, SharedRef<Handler_14128E560>&& t) { p->tHandler = static_cast<SharedRef<Handler_14128E560>&&>(t); }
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

struct ObjectRef_14128E560
{
    State_14128E560* pObject;
    RefCount_14128D6C0* pRefCount;

    ObjectRef_14128E560(const SharedRef<State_14128E560>& o)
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
    ObjectRef_14128E560 tState;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_14128D6C0(const SharedRef<State_14128E560>& o)
        : tText(sub_000000014128D760()), tCallback(MakeCallback()), tState(o), nState(0) {}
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

struct Registry_14128E560
{
    char pad00[0x48];
    Vector_14128D920 tList;         // 0x48

    Handler_14128E560* sub_000000014128E560(Context_14128E560* p2, void* p3, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11);
};

// The parameter goes to its uses through a small class with a constructor, which leaves its argument slot free: a register is saved there.
template <class T> struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x000000014128E560
Handler_14128E560* Registry_14128E560::sub_000000014128E560(Context_14128E560* p2, void* p3, void* p4, void* p5, void* p6, void* p7, void* p8, void* p9, void* p10, void* p11)
{
    ParamHold<Context_14128E560*> t_p2(p2);
    ParamHold<void*> t_p4(p4);
    ParamHold<void*> t_p5(p5);
    ParamHold<void*> t_p6(p6);
    ParamHold<void*> t_p7(p7);
    ParamHold<void*> t_p8(p8);
    ParamHold<void*> t_p9(p9);
    ParamHold<void*> t_p10(p10);
    ParamHold<void*> t_p11(p11);
    SharedRef<State_14128E560> tState = MakeShared<RefCountObject<State_14128E560>, State_14128E560>();
    SharedRef<Handler_14128E560>* const pHandler = &tState.pObject->tHandler;
    *pHandler = MakeShared<HandlerBlock_14128E560, Handler_14128E560>(t_p2.v, p3, t_p4.v, t_p5.v, t_p6.v, t_p7.v, t_p8.v, t_p9.v, t_p10.v, t_p11.v);
    tList.EmplaceBack(reinterpret_cast<const Entry_14128D920&>(static_cast<const Owner_14128D6C0&>(Owner_14128D6C0(tState))));
    return tState.pObject->tHandler.pObject;
}
