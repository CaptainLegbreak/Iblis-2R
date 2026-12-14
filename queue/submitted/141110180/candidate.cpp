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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Callable_141110180
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141110180
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_141110180()
    {
        Callable_141110180* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141110180*)(nWord & ~1ull) : (Callable_141110180*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct D2Object1411E0E90Strc;
void sub_00000001411E0E90(D2Object1411E0E90Strc* pMember);   // 0x00000001411E0E90

struct Object_141110180
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char tMember[0x28];                     // 0x10
    Function_141110180 tCallback;           // 0x38
};

// Scalar deleting destructor (compiler-made in the original): destroys the callback and the member at 0x10, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x0000000141110180
Object_141110180* sub_0000000141110180(Object_141110180* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_141110180();
    sub_00000001411E0E90(reinterpret_cast<D2Object1411E0E90Strc*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
