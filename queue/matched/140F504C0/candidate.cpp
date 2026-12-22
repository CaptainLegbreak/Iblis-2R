#include <new>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct sub_0000000140F0CDA0_Value
{
    int nValue;
};
extern sub_0000000140F0CDA0_Value g_0000000141EBB264;   // 0x0000000141EBB264
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498
extern const char g_00000001417B0228[];   // 0x00000001417B0228
extern const char g_00000001417B9230[];   // 0x00000001417B9230
extern const char g_00000001417AFD80[];   // 0x00000001417AFD80

__forceinline void* Allocate_140F504C0(AllocHook_1407E3940 pfnHook, unsigned long long nSize)
{
    void* pMemory;
    if (pfnHook)
        pMemory = pfnHook(nSize, 8, 0);
    else
        pMemory = sub_00000001407E2F70(nSize, 8, 0);
    return pMemory;
}

struct Base_140F504C0
{
    virtual void Destroy(int nFlags);
};
struct Part_140F504C0
{
    const void* pVtbl;                      // 0x00
    sub_0000000140F0CDA0_Value tKind;       // 0x08
};
template <class T>
__forceinline void Delete_140F504C0(T* p)
{
    ((Base_140F504C0*)p)->Destroy(0);
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct Inner_140F504C0 : Part_140F504C0
{
    __forceinline Inner_140F504C0()
    {
        tKind = g_0000000141EBB498;
        pVtbl = g_00000001417AFD80;
    }
};
struct Middle_140F504C0 : Part_140F504C0
{
    Inner_140F504C0* pInner;                // 0x10

    // non-original: the hook is read before the member is cleared, which is where link-time code generation put the read
    __forceinline explicit Middle_140F504C0(AllocHook_1407E3940& pfnHook)
    {
        tKind = g_0000000141EBB498;
        pVtbl = g_00000001417B9230;
        pfnHook = g_0000000141DE7268;
        pInner = nullptr;
    }
};
struct Outer_140F504C0 : Part_140F504C0
{
    Middle_140F504C0* pMiddle;              // 0x10
    void* pUnk18;                           // 0x18
    void* pUnk20;                           // 0x20

    __forceinline explicit Outer_140F504C0(AllocHook_1407E3940& pfnHook)
    {
        tKind = g_0000000141EBB264;
        pMiddle = nullptr;
        pVtbl = g_00000001417B0228;
        pfnHook = g_0000000141DE7268;
        pUnk18 = nullptr;
        pUnk20 = nullptr;
    }
};

__forceinline Middle_140F504C0* CreateMiddle_140F504C0(AllocHook_1407E3940 pfnHook)
{
    void* pMemory = Allocate_140F504C0(pfnHook, sizeof(Middle_140F504C0));
    if (!pMemory)
        return nullptr;
    Middle_140F504C0* pMiddle = new (pMemory) Middle_140F504C0(pfnHook);
    void* pInnerMemory = Allocate_140F504C0(pfnHook, sizeof(Inner_140F504C0));
    pMiddle->pInner = pInnerMemory ? new (pInnerMemory) Inner_140F504C0 : nullptr;
    if (!pMiddle->pInner)
    {
        Delete_140F504C0(pMiddle);
        return nullptr;
    }
    return pMiddle;
}

// Creates the object with its two parts; null, with nothing left behind, when there is no memory for one of them.
// 0x0000000140F504C0
Outer_140F504C0* sub_0000000140F504C0()
{
    AllocHook_1407E3940 pfnHook = g_0000000141DE7268;
    void* pMemory = Allocate_140F504C0(pfnHook, sizeof(Outer_140F504C0));
    if (!pMemory)
        return nullptr;
    Outer_140F504C0* pOuter = new (pMemory) Outer_140F504C0(pfnHook);
    pOuter->pMiddle = CreateMiddle_140F504C0(pfnHook);
    if (!pOuter->pMiddle)
    {
        Delete_140F504C0(pOuter);
        return nullptr;
    }
    return pOuter;
}
