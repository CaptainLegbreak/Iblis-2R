#include <new>
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void* Alloc_140FED8E0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Counted_140FED8E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

// A counted reference.
template <class T>
struct Ref_140FED8E0
{
    T* p;

    Ref_140FED8E0(T* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&((Counted_140FED8E0*)p)->nRefs);
    }
    ~Ref_140FED8E0() { Release(p); }
    static __forceinline void Release(T* pObject)
    {
        Counted_140FED8E0* pCounted = (Counted_140FED8E0*)pObject;
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
        {
            pCounted->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pCounted, 0);
            else
                sub_00000001407E3030(pCounted, 0);
        }
    }
    Ref_140FED8E0& operator=(const Ref_140FED8E0& t)
    {
        if (t.p != p)
        {
            if (t.p)
                _InterlockedIncrement(&((Counted_140FED8E0*)t.p)->nRefs);
            T* pOld = p;
            p = t.p;
            Release(pOld);
        }
        return *this;
    }
};

struct Object_0000000140FEEBC0;
Object_0000000140FEEBC0* sub_0000000140FEEBC0(Object_0000000140FEEBC0* pThis);   // 0x0000000140FEEBC0

struct Source_140FED8E0
{
    char pad00[0xAC];
    int nAC;                                // 0xAC
};

extern const char g_00000001417BA220[];   // 0x00000001417BA220

struct Object_140FED8E0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Object_140FED8E0* pSelf;                // 0x10
    void* pOwner;                           // 0x18
    void* p20;                              // 0x20
    int nValue;                             // 0x28
    int n2C;                                // 0x2C
    union { Ref_140FED8E0<Object_0000000140FEEBC0> tChild; };   // 0x30

    Object_140FED8E0(void* pTheOwner, int nTheValue, const Source_140FED8E0* pSource)
        : nRefs(0), n0C(0), pSelf(this), pOwner(pTheOwner), p20(nullptr),
          n2C(pSource->nAC)
    {
        nValue = nTheValue;
        pVtbl = g_00000001417BA220;
        new (&tChild) Ref_140FED8E0<Object_0000000140FEEBC0>(nullptr);
    }
};

// Makes the object with its child (0x140FEEBC0); null when either allocation fails.
// 0x0000000140FED8E0
Ref_140FED8E0<Object_140FED8E0> sub_0000000140FED8E0(void* pOwner, int nValue, const Source_140FED8E0* pSource)
{
    void* pMemory = Alloc_140FED8E0(sizeof(Object_140FED8E0), 8);
    Ref_140FED8E0<Object_140FED8E0> tObject(pMemory ? new (pMemory) Object_140FED8E0(pOwner, nValue, pSource) : nullptr);
    if (!tObject.p)
        return nullptr;
    void* pChildMemory = Alloc_140FED8E0(0x48, 8);
    Object_0000000140FEEBC0* pChild = pChildMemory ? sub_0000000140FEEBC0((Object_0000000140FEEBC0*)pChildMemory) : nullptr;
    if (!pChild)
        return nullptr;
    Ref_140FED8E0<Object_0000000140FEEBC0> tChild(pChild);
    tObject.p->tChild = tChild;
    return tObject;
}
