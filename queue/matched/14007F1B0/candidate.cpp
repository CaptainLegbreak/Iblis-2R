struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

struct Callable_14007F1B0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_14007F1B0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_14007F1B0()
    {
        Callable_14007F1B0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_14007F1B0*)(nWord & ~1ull) : (Callable_14007F1B0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_14007F1B0
{
    char aHeader[0x18];                     // 0x00
    Function_14007F1B0 tCallback;           // 0x18
};

// Scalar deleting destructor (compiler-made in the original): destroys the callback, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x000000014007F1B0
Object_14007F1B0* sub_000000014007F1B0(Object_14007F1B0* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_14007F1B0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
