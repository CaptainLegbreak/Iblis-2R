extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Array_140CA9F90;
void sub_0000000140CA9F90(Array_140CA9F90* pMember);   // 0x0000000140CA9F90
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
extern const char g_0000000141797538[];   // 0x0000000141797538

struct Initializer_140CD1C20
{
    Initializer_140CD1C20()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Object_140CD1C20
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char unk0x052[0x188 - 0x52];
    char tMember[0x1C0 - 0x188];            // 0x188
};

// Deleting destructor: sets the class vtable, drops one from the count of open blocking panels when this one was counted,
// destroys the member at 0x188 and the base, then frees the object if asked.
// 0x0000000140CD1C20
Object_140CD1C20* sub_0000000140CD1C20(Object_140CD1C20* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (void**)g_0000000141797538;
    if (pThis->bCounted)
    {
        static Initializer_140CD1C20 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    sub_0000000140CA9F90(reinterpret_cast<Array_140CA9F90*>(pThis->tMember));
    ((Widget_14066E3D0*)pThis)->~Widget_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, sizeof(Object_140CD1C20));
    }
    return pThis;
}
