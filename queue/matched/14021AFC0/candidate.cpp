extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Widget_14066E3D0
{
    ~Widget_14066E3D0();   // 0x000000014066E3D0
};
void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address
extern const char g_0000000141721F28[];   // 0x0000000141721F28

struct Initializer_14021AFC0
{
    Initializer_14021AFC0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Object_14021AFC0
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char unk0x052[0x258 - 0x52];
};

// Deleting destructor: sets the class vtable, drops one from the count of open blocking panels when this one was counted,
// destroys the base, then frees the object if asked.
// 0x000000014021AFC0
Object_14021AFC0* sub_000000014021AFC0(Object_14021AFC0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (void**)g_0000000141721F28;
    if (pThis->bCounted)
    {
        static Initializer_14021AFC0 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, sizeof(Object_14021AFC0));
    }
    return pThis;
}
