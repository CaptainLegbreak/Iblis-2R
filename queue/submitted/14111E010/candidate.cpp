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

struct Callable_14111E010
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
struct Function_14111E010
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_14111E010()
    {
        Callable_14111E010* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_14111E010*)(nWord & ~1ull) : (Callable_14111E010*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct D2Object141240880Strc;
void sub_0000000141240880(D2Object141240880Strc* pMember);   // 0x0000000141240880
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_14111E010
{
    char aData[0x28];

    ~Head_14111E010() { sub_0000000141240880((D2Object141240880Strc*)this); }
};

// The part destroyed as a whole: a callback behind that member.
struct Part_14111E010
{
    Head_14111E010 tHead;                    // 0x00
    Function_14111E010 tCallback;           // 0x28
};

struct Object_14111E010
{
    char unk0x00[0x8];
    Part_14111E010 tPart;                   // 0x08
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object through the
// default allocator when bit 0 of the flags is set.
// 0x000000014111E010
Object_14111E010* sub_000000014111E010(Object_14111E010* pObject, unsigned int nFlags)
{
    pObject->tPart.~Part_14111E010();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
