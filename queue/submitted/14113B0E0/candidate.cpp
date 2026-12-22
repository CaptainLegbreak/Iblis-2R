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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Callable_14113B0E0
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
struct Function_14113B0E0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_14113B0E0()
    {
        Callable_14113B0E0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_14113B0E0*)(nWord & ~1ull) : (Callable_14113B0E0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct GeneratedMessage;
void sub_0000000141226EB0(GeneratedMessage* __restrict pMember);   // 0x0000000141226EB0
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_14113B0E0
{
    char aData[0x30];

    ~Head_14113B0E0() { sub_0000000141226EB0((GeneratedMessage*)this); }
};

// The part destroyed as a whole: a callback behind that member.
struct Part_14113B0E0
{
    Head_14113B0E0 tHead;                    // 0x00
    Function_14113B0E0 tCallback;           // 0x30
};

struct Object_14113B0E0
{
    char unk0x00[0x18];
    Part_14113B0E0 tPart;                   // 0x18
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object through the
// default allocator when bit 0 of the flags is set.
// 0x000000014113B0E0
Object_14113B0E0* sub_000000014113B0E0(Object_14113B0E0* pObject, unsigned int nFlags)
{
    pObject->tPart.~Part_14113B0E0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
