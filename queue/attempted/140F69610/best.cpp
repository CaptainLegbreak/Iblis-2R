#include <new>
#include <intrin.h>
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void* Alloc_140F69610(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Counted_140F69610
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

// A counted reference.
template <class T>
struct Ref_140F69610
{
    T* p;

    Ref_140F69610(T* pObject) : p(pObject)
    {
        if (p)
            _InterlockedIncrement(&((Counted_140F69610*)p)->nRefs);
    }
    ~Ref_140F69610() { Release(p); }
    static __forceinline void Release(T* pObject)
    {
        Counted_140F69610* pCounted = (Counted_140F69610*)pObject;
        if (pCounted && _InterlockedExchangeAdd(&pCounted->nRefs, -1) == 1)
        {
            pCounted->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pCounted, 0);
            else
                sub_0000000140771F10(pCounted, 0);
        }
    }
    Ref_140F69610& operator=(const Ref_140F69610& t)
    {
        if (t.p != p)
        {
            if (t.p)
                _InterlockedIncrement(&((Counted_140F69610*)t.p)->nRefs);
            T* pOld = p;
            p = t.p;
            Release(pOld);
        }
        return *this;
    }
};

struct Object_0000000140F6A8F0;
Object_0000000140F6A8F0* sub_0000000140F6A8F0(Object_0000000140F6A8F0* pThis);   // 0x0000000140F6A8F0

struct Source_140F69610
{
    char pad00[0xAC];
    int nAC;                                // 0xAC
};

extern const char g_00000001416CCC48[];   // 0x00000001416CCC48

struct Object_140F69610
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    Object_140F69610* pSelf;                // 0x10
    void* pOwner;                           // 0x18
    void* p20;                              // 0x20
    int nValue;                             // 0x28
    int n2C;                                // 0x2C
    union { Ref_140F69610<Object_0000000140F6A8F0> tChild; };   // 0x30

    Object_140F69610(void* pTheOwner, int nTheValue, const Source_140F69610* pSource)
        : nRefs(0), n0C(0), pSelf(this), pOwner(pTheOwner), p20(nullptr),
          n2C(pSource->nAC)
    {
        nValue = nTheValue;
        pVtbl = g_00000001416CCC48;
        new (&tChild) Ref_140F69610<Object_0000000140F6A8F0>(nullptr);
    }
};

// Makes the object with its child (0x140F6A8F0); null when either allocation fails.
// 0x0000000140F69610
Ref_140F69610<Object_140F69610> sub_0000000140F69610(void* pOwner, int nValue, const Source_140F69610* pSource)
{
    void* pMemory = Alloc_140F69610(sizeof(Object_140F69610), 8);
    Ref_140F69610<Object_140F69610> tObject(pMemory ? new (pMemory) Object_140F69610(pOwner, nValue, pSource) : nullptr);
    if (!tObject.p)
        return nullptr;
    void* pChildMemory = Alloc_140F69610(0x48, 8);
    Object_0000000140F6A8F0* pChild = pChildMemory ? sub_0000000140F6A8F0((Object_0000000140F6A8F0*)pChildMemory) : nullptr;
    if (!pChild)
        return nullptr;
    Ref_140F69610<Object_0000000140F6A8F0> tChild(pChild);
    tObject.p->tChild = tChild;
    return tObject;
}
