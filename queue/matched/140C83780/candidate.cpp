extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0
struct Widget_1405FEA90
{
    ~Widget_1405FEA90();   // 0x00000001405FEA90
};
void sub_0000000140063C80(void*, int);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AD768[];   // 0x00000001416AD768

struct Initializer_140C83780
{
    Initializer_140C83780()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Object_140C83780
{
    void** pVtbl;                           // 0x000
    char unk0x008[0x51 - 0x08];
    bool bCounted;                          // 0x051
    char unk0x052[0x180 - 0x52];
};

// Deleting destructor: sets the class vtable, drops one from the count of open blocking panels when this one was counted,
// destroys the base, then frees the object if asked.
// 0x0000000140C83780
Object_140C83780* sub_0000000140C83780(Object_140C83780* pThis, unsigned int nFlags)
{
    pThis->pVtbl = (void**)((const char*)g_00000001416AD768);
    if (pThis->bCounted)
    {
        static Initializer_140C83780 s_tInit;
        --*(int*)g_0000000141E9ACD0;
    }
    ((Widget_1405FEA90*)pThis)->~Widget_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pThis);
        else
            sub_0000000140063C80(pThis, sizeof(Object_140C83780));
    }
    return pThis;
}
