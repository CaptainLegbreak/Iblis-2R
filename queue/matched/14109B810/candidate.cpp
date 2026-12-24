struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffer_14109B810
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_14109B810()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_14109B810;
void sub_000000014109A880(Member_14109B810* pMember);   // 0x000000014109A880
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_14109B810
{
    char aData[0xB0];

    ~Head_14109B810() { sub_000000014109A880((Member_14109B810*)this); }
};

// The part destroyed as a whole: a buffer behind that member.
struct Part_14109B810
{
    Head_14109B810 tHead;                    // 0x00
    Buffer_14109B810 tBuffer;     // 0xB0
};

struct Object_14109B810
{
    char unk0x00[0x10];
    Part_14109B810 tPart;         // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object when asked to.
// 0x000000014109B810
Object_14109B810* sub_000000014109B810(Object_14109B810* pThis, unsigned int nFlags)
{
    pThis->tPart.~Part_14109B810();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
