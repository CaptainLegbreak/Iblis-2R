// iblis: tls:exe
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_000000014066E3D0(void* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_0000000140CBAAA0
{
    Initializer_0000000140CBAAA0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

void sub_000000014015BEE0(int nValue, bool bFlag);   // 0x000000014015BEE0
extern void* g_0000000141795358[];   // 0x0000000141795358

struct Panel_140CBAAA0
{
    void** pVtbl;                           // 0x000
    char pad008[0x168 - 0x8];
    bool bHolding;                          // 0x168
};

// Scalar deleting destructor (compiler-made in the original): a panel that still holds the input releases it and
// drops the shared hold count; runs the base destructor, then frees when bit 0 of the flags is set, through the
// sized delete when bit 2 is set and the heap otherwise.
// 0x0000000140CBAAA0
void* sub_0000000140CBAAA0(Panel_140CBAAA0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141795358;
    if (pThis->bHolding)
    {
        sub_000000014015BEE0(1, true);
        static Initializer_0000000140CBAAA0 s_tInit;
        --*(int*)g_0000000141F8A0E0;
        pThis->bHolding = false;
    }
    sub_000000014066E3D0(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0x170);
    }
    return pThis;
}
