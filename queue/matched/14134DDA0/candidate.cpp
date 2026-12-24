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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Target_14134DDA0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_14134DDA0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_14134DDA0() {}
    Callback_14134DDA0(decltype(nullptr)) { nValue = 1; }
    Callback_14134DDA0(const Callback_14134DDA0& t)
    {
        nValue = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_14134DDA0*>(&t)));
    }
    ~Callback_14134DDA0()
    {
        Target_14134DDA0* p = (*(const unsigned char*)&nValue & 1) ? (Target_14134DDA0*)(nValue & ~1ull) : (Target_14134DDA0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the caller gives for the end: the callback and two words of its own.
struct Lambda_14134DDA0
{
    Callback_14134DDA0 tDone;              // 0x00
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
};
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FA118[];   // 0x00000001417FA118
struct CallableBase_14134DDA0
{
    const void* pVtbl;                      // 0x00

    CallableBase_14134DDA0() : pVtbl(g_0000000141717548) {}
};
struct Callable_14134DDA0 : CallableBase_14134DDA0
{
    Lambda_14134DDA0 tLambda;              // 0x08

    Callable_14134DDA0(const Lambda_14134DDA0& t) : tLambda(t) { pVtbl = g_00000001417FA118; }
};
struct Function_14134DDA0 : Callback_14134DDA0
{
    Function_14134DDA0(Lambda_14134DDA0 t)
    {
        nValue = 1;
        void* pMemory = sub_0000000140BB4BD0()->Allocate(sizeof(Callable_14134DDA0), 16);
        if (pMemory != this)
            nValue = (unsigned long long)pMemory | 1;
        ::new (pMemory) Callable_14134DDA0(t);
    }
};
struct RefBase_14134DDA0
{
    virtual void Destroy();   // 0x00000001400784A0

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_14134DDA0() : nUses(1), nWeaks(1) {}
};
struct Bound_14134DDA0
{
    int n;                                  // 0x00
};
struct ImplBase_14134DDA0
{
    virtual void DeletingDestructor();   // 0x0000000140322CB0
};
// The callable: its captures behind its vtable.
struct Impl_14134DDA0 : ImplBase_14134DDA0, Bound_14134DDA0
{
    Impl_14134DDA0(const Bound_14134DDA0& t) : Bound_14134DDA0(t) {}
    void DeletingDestructor() override;   // 0x000000014005F330
};
struct Callback2_14134DDA0 : Callback_14134DDA0
{
    Callback2_14134DDA0(const Bound_14134DDA0& t) { ::new ((void*)this) Impl_14134DDA0(t); }
};
struct Object_14134DDA0
{
    char a[0x98];

    Object_14134DDA0(void* pOwner, int nValue, const Callback_14134DDA0& tStart, Function_14134DDA0 tDone, void* pLast);   // 0x000000014134B790
};
struct Block_14134DDA0 : RefBase_14134DDA0
{
    Object_14134DDA0 tObject;              // 0x10

    Block_14134DDA0(void* pOwner, const int& nValue, const Bound_14134DDA0& tStart, const Lambda_14134DDA0& tDone, void* pLast) : tObject(pOwner, nValue, Callback2_14134DDA0(tStart), Lambda_14134DDA0(tDone), pLast) {}
    void Destroy() override;   // 0x00000001400784A0
};
struct Shared_14134DDA0
{
    Object_14134DDA0* pObject;             // 0x00
    RefBase_14134DDA0* pRep;               // 0x08

    Shared_14134DDA0(Object_14134DDA0* p, RefBase_14134DDA0* pR) { pObject = p; pRep = pR; }
};

// make_shared of the object with a callback for the start.
// 0x000000014134DDA0
Shared_14134DDA0 sub_000000014134DDA0(void* pOwner, const int& rValue, const Bound_14134DDA0& tStart, const Lambda_14134DDA0& tDone, void* pLast)
{
    // non-original: the value seen through a pointer, which settles the registers of the first two arguments.
    const int* const& pValue = &rValue;
    const int& nValue = *pValue;
    Block_14134DDA0* pBlock = new Block_14134DDA0(pOwner, nValue, tStart, tDone, pLast);
    return Shared_14134DDA0(&pBlock->tObject, pBlock);
}
