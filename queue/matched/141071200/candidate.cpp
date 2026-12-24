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

struct Callable_141071200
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
struct Function_141071200
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_141071200()
    {
        Callable_141071200* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141071200*)(nWord & ~1ull) : (Callable_141071200*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Array_140B8F940;
void sub_0000000140B8F940(Array_140B8F940* pArray);   // 0x0000000140B8F940

struct Object_141071200
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Function_141071200 tCallback;           // 0x10
    char pad20[0x38 - 0x20];
    char tMember[8];                        // 0x38, an Array_140B8F940
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at 0x38 and the callback, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x0000000141071200
Object_141071200* sub_0000000141071200(Object_141071200* pObject, unsigned int nFlags)
{
    sub_0000000140B8F940(reinterpret_cast<Array_140B8F940*>(pObject->tMember));
    pObject->tCallback.~Function_141071200();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
