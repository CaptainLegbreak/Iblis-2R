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

struct Buffer_14107E900
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_14107E900()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_14107E900;
void sub_0000000140751D80(Member_14107E900* pMember);   // 0x0000000140751D80
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_14107E900
{
    char aData[0x80];

    ~Head_14107E900() { sub_0000000140751D80((Member_14107E900*)this); }
};

// The part destroyed as a whole: a buffer behind that member.
struct Part_14107E900
{
    Head_14107E900 tHead;                    // 0x00
    Buffer_14107E900 tBuffer;     // 0x80
};

struct Object_14107E900
{
    char unk0x00[0x10];
    Part_14107E900 tPart;         // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object when asked to.
// 0x000000014107E900
Object_14107E900* sub_000000014107E900(Object_14107E900* pThis, unsigned int nFlags)
{
    pThis->tPart.~Part_14107E900();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
