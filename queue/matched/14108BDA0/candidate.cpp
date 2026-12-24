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

struct Callable_14108BDA0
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
struct Function_14108BDA0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_14108BDA0()
    {
        Callable_14108BDA0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_14108BDA0*)(nWord & ~1ull) : (Callable_14108BDA0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct D2Object14115C650Strc;
void sub_000000014115C650(D2Object14115C650Strc* pMember);   // 0x000000014115C650

struct Object_14108BDA0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char tMember[0x28];                     // 0x10
    Function_14108BDA0 tCallback;           // 0x38
};

// Scalar deleting destructor (compiler-made in the original): destroys the callback and the member at 0x10, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x000000014108BDA0
Object_14108BDA0* sub_000000014108BDA0(Object_14108BDA0* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_14108BDA0();
    sub_000000014115C650(reinterpret_cast<D2Object14115C650Strc*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
