// iblis: std:c++17
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

// The reference counts of a shared object.
class __declspec(novtable) RefCount
{
public:
    RefCount() : nUses(1), nWeaks(1) {}
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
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
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void Release()
    {
        const long nOld = _InterlockedExchangeAdd(&nUses, -1);
        if (nOld == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    SharedRef() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef(T* p, RefCount* c) : pObject(p), pRefCount(c) {}
    SharedRef(const SharedRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    ~SharedRef()
    {
        if (pRefCount)
            pRefCount->Release();
    }
    static void Replace(RefCount*& pOld, RefCount* pNew)
    {
        RefCount* p = pOld;
        pOld = pNew;
        if (p)
            p->Release();
    }
    SharedRef& operator=(const SharedRef& o)
    {
        SharedRef t(o);
        pObject = t.pObject;
        Replace(pRefCount, t.pRefCount);
        t.pRefCount = nullptr;
        return *this;
    }
    SharedRef& operator=(SharedRef&& o);   // 0x0000000140097000
};
template <class T> struct WeakRef
{
    T* pObject;            // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef(const WeakRef& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount)
            pRefCount->AddWeak();
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held
{
    virtual void Destroy(unsigned int nFlags);
};

struct Source;
struct Owner;
struct Param;
// What a parameter calls when it changes: a function of the owner's with the source and the parameter's number.
struct Changed
{
    void* pfnCall;              // 0x00
    WeakRef<Owner> tOwner;      // 0x08
    SharedRef<Source> tSource;  // 0x18
    char unk0x28[0x8];
    int nParam;                 // 0x30

    Changed(void* pfn, const WeakRef<Owner>& o, const SharedRef<Source>& s, int n) : pfnCall(pfn), tOwner(o), tSource(s), nParam(n) {}
    Changed(const Changed& o);
    ~Changed();
};
// The holder of such a call: in the slot, or on the heap when bit 0 is set.
struct Callback
{
    Tagged14005F1C0 tTagged;    // 0x00
    char aBuffer[0x20];         // 0x08

    Callback() { tTagged.nValue = 1; }
    explicit Callback(Changed tCall);   // 0x0000000140D641B0
    ~Callback()
    {
        Held* pHeld = tTagged.bHeap ? (Held*)(tTagged.nValue & ~1ull) : (Held*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
void sub_0000000140D63A60(Param* pParam, const Callback* pChanged);   // 0x0000000140D63A60

// A parameter of a sound effect.
struct Param
{
    Param(float f0, float f4, float f8) : fMinimum(f0), fMaximum(f4), fValue(f8) {}

    float fMinimum;             // 0x00
    float fMaximum;             // 0x04
    float fValue;               // 0x08
    Callback tChanged;          // 0x10
};

struct __declspec(novtable) EffectBase
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;

    unsigned int nId = 0xFFFFFFFF;   // 0x08
    SharedRef<Source> tSource;  // 0x10
};
struct Effect : EffectBase   // vtable 0x00000001417A2FA8
{
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140D64AA0

    Param t20{ -60.0f, 0.0f, 0.0f }; // 0x20
    Param t58{ 10.0f, 200.0f, 50.0f }; // 0x58
    Param t90{ 20.0f, 1000.0f, 50.0f }; // 0x90
    Param tC8{ 0.0f, 30.0f, 0.0f }; // 0xC8
};
// The counts with the effect in place.
struct EffectBlock : RefCount   // vtable 0x00000001417320F0
{
    __forceinline EffectBlock() : tEffect() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x00000001400784A0
    int GetDeleter() override;    // 0x0000000140087430
    void Destroy() override;      // 0x0000000140087420
    void DeleteThis() override;   // 0x0000000140087400

    Effect tEffect;   // 0x10
};

SharedRef<Source> sub_0000000140D60270(const char* szSource);   // 0x0000000140D60270
void sub_0000000140D63C00();   // 0x0000000140D63C00

struct Owner
{
    void* p00;                  // 0x00
    WeakRef<Owner> tSelf;       // 0x08

    bool Create(SharedRef<Effect>* pOut, const char* szSource);
};

__forceinline SharedRef<Effect> MakeEffect()
{
    void* const pMemory = GetAllocator()->Allocate(sizeof(EffectBlock), 16);
    EffectBlock* const pBlock = !pMemory ? nullptr : new (pMemory) EffectBlock();
    SharedRef<Effect> t;
    t.pObject = &pBlock->tEffect;
    t.pRefCount = pBlock;
    return t;
}

__forceinline void Connect(Param& tParam, const WeakRef<Owner>& tOwner, const SharedRef<Source>& tSource, int nParam)
{
    const Callback tCallback(Changed((void*)sub_0000000140D63C00, tOwner, tSource, nParam));
    sub_0000000140D63A60(&tParam, &tCallback);
}

// Makes an effect on a source and has its parameters call back when they change.
// 0x0000000140D61DE0
bool Owner::Create(SharedRef<Effect>* pOut, const char* szSource)
{
    SharedRef<Effect> tEffect = MakeEffect();
    *pOut = tEffect;
    pOut->pObject->tSource = sub_0000000140D60270(szSource);
    Connect(tEffect.pObject->t20, tSelf, pOut->pObject->tSource, 0);
    Connect(tEffect.pObject->t58, tSelf, pOut->pObject->tSource, 1);
    Connect(tEffect.pObject->t90, tSelf, pOut->pObject->tSource, 2);
    Connect(tEffect.pObject->tC8, tSelf, pOut->pObject->tSource, 3);
    return true;
}
