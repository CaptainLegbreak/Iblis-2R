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
extern const char g_0000000141745918[];   // 0x0000000141745918

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_00000001406BD140
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot. Kept as a
// helper on the slot's address so the object pointer is not known non-null at the free below.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_00000001406BD140* pHeld = pTagged->bHeap ? (Held_00000001406BD140*)(pTagged->nValue & ~1ull) : (Held_00000001406BD140*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Base_140688160
{
    ~Base_140688160();   // 0x00000001406736F0
    const void* pVtbl;                          // 0x000
    char aData[0x550];
};

struct Object_00000001406BD140 : Base_140688160
{
    Tagged14005F1C0 tTagged;    // 0x558
    char aPad560[0x20];
};

// Scalar deleting destructor: destroys the held object (inline or on the heap) and resets its tagged slot, runs the base
// class's destructor, then frees the object when bit 0 of the flags is set (sized delete for bit 2, else the allocator).
// 0x00000001406BD140
Object_00000001406BD140* sub_00000001406BD140(Object_00000001406BD140* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141745918;
    DestroyHeld(&pObject->tTagged);
    pObject->Base_140688160::~Base_140688160();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x580);
    }
    return pObject;
}
