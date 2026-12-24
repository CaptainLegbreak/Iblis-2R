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

struct Callable_1410998E0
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
struct Function_1410998E0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    ~Function_1410998E0()
    {
        Callable_1410998E0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410998E0*)(nWord & ~1ull) : (Callable_1410998E0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct D2Object1411BBEE0Strc;
void sub_00000001411BBEE0(D2Object1411BBEE0Strc* pMember);   // 0x00000001411BBEE0
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_1410998E0
{
    char aData[0x28];

    ~Head_1410998E0() { sub_00000001411BBEE0((D2Object1411BBEE0Strc*)this); }
};

// The part destroyed as a whole: a callback behind that member.
struct Part_1410998E0
{
    Head_1410998E0 tHead;                    // 0x00
    Function_1410998E0 tCallback;           // 0x28
};

struct Object_1410998E0
{
    char unk0x00[0x8];
    Part_1410998E0 tPart;                   // 0x08
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object through the
// default allocator when bit 0 of the flags is set.
// 0x00000001410998E0
Object_1410998E0* sub_00000001410998E0(Object_1410998E0* pObject, unsigned int nFlags)
{
    pObject->tPart.~Part_1410998E0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
