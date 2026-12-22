// 0x000000014130F6F0  builds a listener state with its shared handler and queues a record that refers to it weakly
// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)
#include "D2R/Allocator.h"

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

extern void* g_00000001417F6E20[];   // 0x00000001417F6E20

// The object a tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
};

// A blz::function-style callback slot: bit 0 set means a heap pointer (1 alone is empty), clear means the object
// lives in the slot.
struct Slot_14130F4B0
{
    unsigned long long nValue;
    int aStorage[8];

    Slot_14130F4B0()
    {
        nValue = 1;
        for (int i = 0; i < 8; ++i)
            aStorage[i] = 0;
    }
    explicit Slot_14130F4B0(void** pVtbl) { nValue = (unsigned long long)pVtbl; }
    Slot_14130F4B0(Slot_14130F4B0&& tOther) { nValue = 1; sub_000000014008F8C0(&nValue, &tOther.nValue); }
    ~Slot_14130F4B0()
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Slot_14130F4B0& operator=(Slot_14130F4B0&& tOther)
    {
        IPayload_14008F8C0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &tOther.nValue);
        return *this;
    }
    IPayload_14008F8C0* Get()
    {
        { if (!((*(unsigned char*)&nValue & 1))) return (IPayload_14008F8C0*)this; return (IPayload_14008F8C0*)(nValue & ~1ull); }
    }
};

// Builds an empty callback and move-assigns a fresh one into it; returns it, or the default handler when it is empty.
// (sub_000000014130F4B0, inlined here)
__forceinline Slot_14130F4B0 MakeCallback()
{
    Slot_14130F4B0 tSlot;
    tSlot = Slot_14130F4B0();
    if (!tSlot.Get())
        return Slot_14130F4B0(g_00000001417F6E20);
    return static_cast<Slot_14130F4B0&&>(tSlot);
}

class __declspec(novtable) RefCount_141313C50
{
public:
    RefCount_141313C50() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual void* Slot0();   // 0x0000000140087430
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
    RefCount_141313C50* pRefCount;    // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount_141313C50* c) : pObject(p), pRefCount(c) {}
    SharedRef(SharedRef&& o) : pObject(o.pObject), pRefCount(o.pRefCount) { o.pObject = nullptr; o.pRefCount = nullptr; }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    void Swap(SharedRef& o)
    {
        T* p = pObject; pObject = o.pObject; o.pObject = p;
        RefCount_141313C50* c = pRefCount; pRefCount = o.pRefCount; o.pRefCount = c;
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
    tResult.pRefCount = reinterpret_cast<RefCount_141313C50*>(pRep);
    return tResult;
}

struct Source_141336000;
struct Context_141336000;
struct Handler_14130F6F0
{
    char aData[0xD0];

    Handler_14130F6F0(Source_141336000* pSource, Context_141336000* pContext);   // 0x0000000141336000
};

// The handler's control block, whose Destroy is a body of its own.
struct HandlerBlock_14130F6F0 : RefCount_141313C50
{
    union { Handler_14130F6F0 tObject; };         // 0x10

    template <class... A> HandlerBlock_14130F6F0(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x000000014131A210
    void DeleteThis() override;   // 0x0000000140087400
};

// The make_shared control block: counts, then the object in place.
template <class T> struct RefCountObject : RefCount_141313C50
{
    union { T tObject; };         // 0x10

    template <class... A> RefCountObject(A&... a) : tObject(a...) {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    void Destroy() override;   // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400
    
};

extern const char g_00000001417F6E50[];   // 0x00000001417F6E50
struct State_14130F6F0
{
    const void* pVtbl;                        // 0x00
    SharedRef<Handler_14130F6F0> tHandler;    // 0x08

    State_14130F6F0() : pVtbl(g_00000001417F6E50) {}
};

struct Text_141313CF0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    Text_141313CF0(const Text_141313CF0&);
    ~Text_141313CF0() {}
};
Text_141313CF0 sub_0000000141313CF0();   // 0x0000000141313CF0

struct ObjectRef_14130F6F0
{
    State_14130F6F0* pObject;
    RefCount_141313C50* pRefCount;

    ObjectRef_14130F6F0(const SharedRef<State_14130F6F0>& o)
    {
        pObject = o.pObject;
        pRefCount = o.pRefCount;
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
};
struct Owner_141313C50
{
    Text_141313CF0 tText;                     // 0x00
    Slot_14130F4B0 tCallback;                 // 0x28
    ObjectRef_14130F6F0 tState;               // 0x50
    int nState;                               // 0x60

    __forceinline Owner_141313C50(const SharedRef<State_14130F6F0>& o)
        : tText(sub_0000000141313CF0()), tCallback(MakeCallback()), tState(o), nState(0) {}
    ~Owner_141313C50();   // 0x0000000141313C50
};

struct List_141313EB0
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;

    void Push(Owner_141313C50&& tRecord);   // 0x0000000141313EB0
};

struct Registry_14130F6F0
{
    char pad00[0x48];
    List_141313EB0 tList;         // 0x48

    Handler_14130F6F0* sub_000000014130F6F0(Source_141336000* pSource, Context_141336000* pContext);
};

// 0x000000014130F6F0
Handler_14130F6F0* Registry_14130F6F0::sub_000000014130F6F0(Source_141336000* pSource, Context_141336000* pContext)
{
    SharedRef<State_14130F6F0> tState = MakeShared<RefCountObject<State_14130F6F0>, State_14130F6F0>();
    tState.pObject->tHandler = MakeShared<HandlerBlock_14130F6F0, Handler_14130F6F0>(pSource, pContext);
    tList.Push(Owner_141313C50(tState));
    return tState.pObject->tHandler.pObject;
}
