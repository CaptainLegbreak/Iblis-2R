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

struct Callable_1411106F0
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
struct Function_1411106F0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1411106F0()
    {
        Callable_1411106F0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1411106F0*)(nWord & ~1ull) : (Callable_1411106F0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Message_1411EBD90;
void sub_00000001411EBD90(Message_1411EBD90* pMember);   // 0x00000001411EBD90

struct Object_1411106F0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char tMember[0x28];                     // 0x10
    Function_1411106F0 tCallback;           // 0x38
};

// Scalar deleting destructor (compiler-made in the original): destroys the callback and the member at 0x10, then frees the object through
// the default allocator when bit 0 of the flags is set.
// 0x00000001411106F0
Object_1411106F0* sub_00000001411106F0(Object_1411106F0* pObject, unsigned int nFlags)
{
    pObject->tCallback.~Function_1411106F0();
    sub_00000001411EBD90(reinterpret_cast<Message_1411EBD90*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
