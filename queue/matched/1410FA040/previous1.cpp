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

struct Callable_1410FA040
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
struct Function_1410FA040
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1410FA040()
    {
        Callable_1410FA040* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410FA040*)(nWord & ~1ull) : (Callable_1410FA040*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

extern const char g_00000001417BDE88[];   // 0x00000001417BDE88

struct Object_1410FA040
{
    const void* pVtbl;                      // 0x00
    Function_1410FA040 tCallback;           // 0x08
};

// Scalar deleting destructor: destroys the callback, then frees the object through the default allocator when bit 0
// of the flags is set.
// 0x00000001410FA040
Object_1410FA040* sub_00000001410FA040(Object_1410FA040* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BDE88;
    pObject->tCallback.~Function_1410FA040();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
