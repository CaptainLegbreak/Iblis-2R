// iblis: std:c++17
#include <new> // 17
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
struct Target_1412C6610
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412C6610
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Callback_1412C6610() {}
    Callback_1412C6610(decltype(nullptr)) { nValue = 1; }
    Callback_1412C6610(const Callback_1412C6610& t)
    {
        nValue = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_1412C6610*>(&t)));
    }
    ~Callback_1412C6610()
    {
        Target_1412C6610* p = (*(const unsigned char*)&nValue & 1) ? (Target_1412C6610*)(nValue & ~1ull) : (Target_1412C6610*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
// What the caller gives for the end: the callback and two words of its own.
struct Lambda_1412C6610
{
    Callback_1412C6610 tDone;              // 0x00
    unsigned long long n28;                 // 0x28
    unsigned long long n30;                 // 0x30
};
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170CC00[];   // 0x000000014170CC00
struct CallableBase_1412C6610
{
    const void* pVtbl;                      // 0x00

    CallableBase_1412C6610() : pVtbl(g_000000014162B7F8) {}
};
struct Callable_1412C6610 : CallableBase_1412C6610
{
    Lambda_1412C6610 tLambda;              // 0x08

    Callable_1412C6610(const Lambda_1412C6610& t) : tLambda(t) { pVtbl = g_000000014170CC00; }
};
struct Function_1412C6610 : Callback_1412C6610
{
    Function_1412C6610(Lambda_1412C6610 t)
    {
        nValue = 1;
        void* pMemory = sub_0000000140B3AC60()->Allocate(sizeof(Callable_1412C6610), 16);
        if (pMemory != this)
            nValue = (unsigned long long)pMemory | 1;
        ::new (pMemory) Callable_1412C6610(t);
    }
};
struct RefBase_1412C6610
{
    virtual void Destroy();   // 0x000000014006E660

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    RefBase_1412C6610() : nUses(1), nWeaks(1) {}
};
struct Object_1412C6610
{
    char a[0x98];

    Object_1412C6610(void* pOwner, int nValue, const Callback_1412C6610& tStart, Function_1412C6610 tDone, void* pLast);   // 0x00000001412C4630
};
struct Block_1412C6610 : RefBase_1412C6610
{
    Object_1412C6610 tObject;              // 0x10

    Block_1412C6610(void* pOwner, const int& nValue, decltype(nullptr), const Lambda_1412C6610& tDone, void* pLast) : tObject(pOwner, nValue, nullptr, Lambda_1412C6610(tDone), pLast) {}
    void Destroy() override;   // 0x000000014006E660
};
struct Shared_1412C6610
{
    Object_1412C6610* pObject;             // 0x00
    RefBase_1412C6610* pRep;               // 0x08

    Shared_1412C6610(Object_1412C6610* p, RefBase_1412C6610* pR) { pObject = p; pRep = pR; }
};

// make_shared of the object with no first callback.
// 0x00000001412C6610
Shared_1412C6610 sub_00000001412C6610(void* pOwner, const int& nValue, decltype(nullptr), const Lambda_1412C6610& tDone, void* pLast)
{
    Block_1412C6610* pBlock = new Block_1412C6610(pOwner, nValue, nullptr, tDone, pLast);
    return Shared_1412C6610(&pBlock->tObject, pBlock);
}
