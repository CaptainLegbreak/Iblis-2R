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
extern const char g_0000000141658D78[];   // 0x0000000141658D78

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_000000014064D990
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_000000014064D990* pHeld = pTagged->bHeap ? (Held_000000014064D990*)(pTagged->nValue & ~1ull) : (Held_000000014064D990*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct Base_140618770
{
    ~Base_140618770();   // 0x0000000140603E40
    const void* pVtbl;                          // 0x000
    char aData[0x550];
};

struct Object_000000014064D990 : Base_140618770
{
    Tagged14005F1C0 tTagged;    // 0x558
    char aPad560[0x20];
};

// Scalar deleting destructor: destroys the held object (inline or on the heap) and resets its tagged slot, runs the base
// class's destructor, then frees the object when bit 0 of the flags is set (sized delete for bit 2, else the allocator).
// 0x000000014064D990
Object_000000014064D990* sub_000000014064D990(Object_000000014064D990* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141658D78;
    DestroyHeld(&pObject->tTagged);
    pObject->Base_140618770::~Base_140618770();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            (&g_0000000141998D18)->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x580);
    }
    return pObject;
}
