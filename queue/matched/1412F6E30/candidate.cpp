struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_00000001412F7880(void* a0);   // 0x00000001412F7880
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
extern const char g_0000000141713C18[];   // 0x0000000141713C18
extern const char g_0000000141713C00[];   // 0x0000000141713C00
extern char g_000000014162FB10[];   // 0x000000014162FB10

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_00000001412F6E30
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_00000001412F6E30* pHeld = pTagged->bHeap ? (Held_00000001412F6E30*)(pTagged->nValue & ~1ull) : (Held_00000001412F6E30*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct Object_00000001412F6E30
{
    const void* pVtbl;          // 0x00
    const void* pSecondVtbl;    // 0x08
    char aPad10[0x20];
    char aMember30[0x10];       // 0x30
    Tagged14005F1C0 tTagged;    // 0x40
};

// Scalar deleting destructor of a message with two bases: sets both vtables, clears the fields, destroys the held object
// (inline or on the heap) and resets its tagged slot, destroys the member, restores the second base's vtable, then frees
// the object when bit 0 of the flags is set.
// 0x00000001412F6E30
Object_00000001412F6E30* sub_00000001412F6E30(Object_00000001412F6E30* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141713C18;
    pObject->pSecondVtbl = g_0000000141713C00;
    sub_00000001412F7880(pObject);
    DestroyHeld(&pObject->tTagged);
    sub_0000000141298C60((Owner_0000000141298C60*)pObject->aMember30);
    pObject->pSecondVtbl = g_000000014162FB10;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
