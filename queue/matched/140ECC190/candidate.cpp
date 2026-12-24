#include <new>
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct sub_0000000140E88A70_Value
{
    int nValue;
};
extern sub_0000000140E88A70_Value g_0000000141DCBEA0;   // 0x0000000141DCBEA0
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4
extern const char g_00000001416C2C28[];   // 0x00000001416C2C28
extern const char g_00000001416CBC58[];   // 0x00000001416CBC58
extern const char g_00000001416C2780[];   // 0x00000001416C2780

__forceinline void* Allocate_140ECC190(AllocHook_140772820 pfnHook, unsigned long long nSize)
{
    void* pMemory;
    if (pfnHook)
        pMemory = pfnHook(nSize, 8, 0);
    else
        pMemory = sub_0000000140771E50(nSize, 8, 0);
    return pMemory;
}

struct Base_140ECC190
{
    virtual void Destroy(int nFlags);
};
struct Part_140ECC190
{
    const void* pVtbl;                      // 0x00
    sub_0000000140E88A70_Value tKind;       // 0x08
};
template <class T>
__forceinline void Delete_140ECC190(T* p)
{
    ((Base_140ECC190*)p)->Destroy(0);
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct Inner_140ECC190 : Part_140ECC190
{
    __forceinline Inner_140ECC190()
    {
        tKind = g_0000000141DCC0C4;
        pVtbl = g_00000001416C2780;
    }
};
struct Middle_140ECC190 : Part_140ECC190
{
    Inner_140ECC190* pInner;                // 0x10

    // non-original: the hook is read before the member is cleared, which is where link-time code generation put the read
    __forceinline explicit Middle_140ECC190(AllocHook_140772820& pfnHook)
    {
        tKind = g_0000000141DCC0C4;
        pVtbl = g_00000001416CBC58;
        pfnHook = g_0000000141CF8060;
        pInner = nullptr;
    }
};
struct Outer_140ECC190 : Part_140ECC190
{
    Middle_140ECC190* pMiddle;              // 0x10
    void* pUnk18;                           // 0x18
    void* pUnk20;                           // 0x20

    __forceinline explicit Outer_140ECC190(AllocHook_140772820& pfnHook)
    {
        tKind = g_0000000141DCBEA0;
        pMiddle = nullptr;
        pVtbl = g_00000001416C2C28;
        pfnHook = g_0000000141CF8060;
        pUnk18 = nullptr;
        pUnk20 = nullptr;
    }
};

__forceinline Middle_140ECC190* CreateMiddle_140ECC190(AllocHook_140772820 pfnHook)
{
    void* pMemory = Allocate_140ECC190(pfnHook, sizeof(Middle_140ECC190));
    if (!pMemory)
        return nullptr;
    Middle_140ECC190* pMiddle = new (pMemory) Middle_140ECC190(pfnHook);
    void* pInnerMemory = Allocate_140ECC190(pfnHook, sizeof(Inner_140ECC190));
    pMiddle->pInner = pInnerMemory ? new (pInnerMemory) Inner_140ECC190 : nullptr;
    if (!pMiddle->pInner)
    {
        Delete_140ECC190(pMiddle);
        return nullptr;
    }
    return pMiddle;
}

// Creates the object with its two parts; null, with nothing left behind, when there is no memory for one of them.
// 0x0000000140ECC190
Outer_140ECC190* sub_0000000140ECC190()
{
    AllocHook_140772820 pfnHook = g_0000000141CF8060;
    void* pMemory = Allocate_140ECC190(pfnHook, sizeof(Outer_140ECC190));
    if (!pMemory)
        return nullptr;
    Outer_140ECC190* pOuter = new (pMemory) Outer_140ECC190(pfnHook);
    pOuter->pMiddle = CreateMiddle_140ECC190(pfnHook);
    if (!pOuter->pMiddle)
    {
        Delete_140ECC190(pOuter);
        return nullptr;
    }
    return pOuter;
}
