// iblis: std:c++17
#include <new>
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412C6830
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412C6830
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_1412C6830() {}
    Callback_1412C6830(decltype(nullptr)) { nValue = 1; }
    Callback_1412C6830(const Callback_1412C6830& t)
    {
        nValue = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412C6830*>(&t)));
    }
    ~Callback_1412C6830()
    {
        Target_1412C6830* p = (*(const unsigned char*)&nValue & 1) ? (Target_1412C6830*)(nValue & ~1ull) : (Target_1412C6830*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the caller gives for the end: the callback and two words of its own.
struct Lambda_1412C6830
{
    Callback_1412C6830 tDone;              // 0x00
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170CB48[];   // 0x000000014170CB48
struct CallableBase_1412C6830
{
    const void* pVtbl;                      // 0x00

    CallableBase_1412C6830() : pVtbl(g_000000014162B7F8) {}
};
struct Callable_1412C6830 : CallableBase_1412C6830
{
    Lambda_1412C6830 tLambda;              // 0x08

    Callable_1412C6830(const Lambda_1412C6830& t) : tLambda(t) { pVtbl = g_000000014170CB48; }
};
struct Function_1412C6830 : Callback_1412C6830
{
    Function_1412C6830(Lambda_1412C6830 t)
    {
        nValue = 1;
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Callable_1412C6830), 16);
        if (pMemory != this)
            nValue = (unsigned long long)pMemory | 1;
        ::new (pMemory) Callable_1412C6830(t);
    }
};
struct RefBase_1412C6830
{
    virtual void Destroy();   // 0x000000014006E660

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_1412C6830() : nUses(1), nWeaks(1) {}
};
struct Bound_1412C6830
{
    int n;                                  // 0x00
};
struct ImplBase_1412C6830
{
    virtual void DeletingDestructor();   // 0x00000001402D97C0
};
// The callable: its captures behind its vtable.
struct Impl_1412C6830 : ImplBase_1412C6830, Bound_1412C6830
{
    Impl_1412C6830(const Bound_1412C6830& t) : Bound_1412C6830(t) {}
    void DeletingDestructor() override;   // 0x000000014005F110
};
struct Callback2_1412C6830 : Callback_1412C6830
{
    Callback2_1412C6830(const Bound_1412C6830& t) { ::new ((void*)this) Impl_1412C6830(t); }
};
struct Object_1412C6830
{
    char a[0x98];

    Object_1412C6830(void* pOwner, int nValue, const Callback_1412C6830& tStart, Function_1412C6830 tDone, void* pLast);   // 0x00000001412C4630
};
struct Block_1412C6830 : RefBase_1412C6830
{
    Object_1412C6830 tObject;              // 0x10

    Block_1412C6830(void* pOwner, const int& nValue, const Bound_1412C6830& tStart, const Lambda_1412C6830& tDone, void* pLast) : tObject(pOwner, nValue, Callback2_1412C6830(tStart), Lambda_1412C6830(tDone), pLast) {}
    void Destroy() override;   // 0x000000014006E660
};
struct Shared_1412C6830
{
    Object_1412C6830* pObject;             // 0x00
    RefBase_1412C6830* pRep;               // 0x08

    Shared_1412C6830(Object_1412C6830* p, RefBase_1412C6830* pR) { pObject = p; pRep = pR; }
};

// make_shared of the object with a callback for the start.
// 0x00000001412C6830
Shared_1412C6830 sub_00000001412C6830(void* pOwner, const int& rValue, const Bound_1412C6830& tStart, const Lambda_1412C6830& tDone, void* pLast)
{
    // non-original: the value seen through a pointer, which settles the registers of the first two arguments.
    const int* const& pValue = &rValue;
    const int& nValue = *pValue;
    Block_1412C6830* pBlock = new Block_1412C6830(pOwner, nValue, tStart, tDone, pLast);
    return Shared_1412C6830(&pBlock->tObject, pBlock);
}
