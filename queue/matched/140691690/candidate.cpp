union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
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
extern const char g_0000000141741278[];   // 0x0000000141741278

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_0000000140691690
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_0000000140691690* pHeld = pTagged->bHeap ? (Held_0000000140691690*)(pTagged->nValue & ~1ull) : (Held_0000000140691690*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0

void sub_00000001401619A0();   // 0x00000001401619A0
void sub_00000001415B0A60();   // 0x00000001415B0A60
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

struct Initializer_0000000140691690
{
    Initializer_0000000140691690()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Base_14066E3D0
{
    char unk0x00[0x168];

    ~Base_14066E3D0();   // 0x000000014066E3D0
};

struct Object_0000000140691690
{
    const void* pVtbl;                          // 0x000
    char pad8[0x51 - 0x08];
    bool bCounted;                              // 0x051
    char pad52[0x190 - 0x52];
    Tagged14005F1C0 tTagged;                    // 0x190
    char aPad198[0x1C0 - 0x198];
};

// Scalar deleting destructor: drops the shared counter when the object was counted, destroys the held object (inline or on the heap) and resets its tagged slot, runs the base
// class's destructor, then frees the object when bit 0 of the flags is set (sized delete for bit 2, else the allocator).
// 0x0000000140691690
Object_0000000140691690* sub_0000000140691690(Object_0000000140691690* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141741278;
    if (pObject->bCounted)
    {
        static Initializer_0000000140691690 s_tInit;
        --*(int*)g_0000000141F8A0E0;
    }
    DestroyHeld(&pObject->tTagged);
    ((Base_14066E3D0*)pObject)->~Base_14066E3D0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x1C0);
    }
    return pObject;
}
