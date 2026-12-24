union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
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
extern const char g_00000001416545F0[];   // 0x00000001416545F0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_0000000140621B00
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_0000000140621B00* pHeld = pTagged->bHeap ? (Held_0000000140621B00*)(pTagged->nValue & ~1ull) : (Held_0000000140621B00*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

void sub_0000000140135760();   // 0x0000000140135760
void sub_00000001415222E0();   // 0x00000001415222E0
// iblis: differs the static's destructor; LTCG folded its this pointer to the global

struct Initializer_0000000140621B00
{
    Initializer_0000000140621B00()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Base_1405FEA90
{
    char unk0x00[0x168];

    ~Base_1405FEA90();   // 0x00000001405FEA90
};

struct Object_0000000140621B00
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
// 0x0000000140621B00
Object_0000000140621B00* sub_0000000140621B00(Object_0000000140621B00* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416545F0;
    if (pObject->bCounted)
    {
        static Initializer_0000000140621B00 s_tInit;
        --*(int*)g_0000000141E9ACD0;
    }
    DestroyHeld(&pObject->tTagged);
    ((Base_1405FEA90*)pObject)->~Base_1405FEA90();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1C0);
    }
    return pObject;
}
