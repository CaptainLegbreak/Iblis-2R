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

struct Callable_1410F5570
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
struct Function_1410F5570
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1410F5570()
    {
        Callable_1410F5570* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410F5570*)(nWord & ~1ull) : (Callable_1410F5570*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Array_140C0A610;
void sub_0000000140C0A610(Array_140C0A610* pArray);   // 0x0000000140C0A610

struct Object_1410F5570
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Function_1410F5570 tCallback;           // 0x10
    char pad20[0x38 - 0x20];
    char tMember[8];                        // 0x38, an Array_140C0A610
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at 0x38 and the callback, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x00000001410F5570
Object_1410F5570* sub_00000001410F5570(Object_1410F5570* pObject, unsigned int nFlags)
{
    sub_0000000140C0A610(reinterpret_cast<Array_140C0A610*>(pObject->tMember));
    pObject->tCallback.~Function_1410F5570();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
