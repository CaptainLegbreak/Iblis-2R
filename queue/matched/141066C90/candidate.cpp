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

struct Buffer_141066C90
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_141066C90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_141066C90;
void sub_0000000141065D80(Member_141066C90* pMember);   // 0x0000000141065D80
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_141066C90
{
    char aData[0x60];

    ~Head_141066C90() { sub_0000000141065D80((Member_141066C90*)this); }
};

// The part destroyed as a whole: a buffer behind that member.
struct Part_141066C90
{
    Head_141066C90 tHead;                    // 0x00
    Buffer_141066C90 tBuffer;     // 0x60
};

struct Object_141066C90
{
    char unk0x00[0x10];
    Part_141066C90 tPart;         // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object when asked to.
// 0x0000000141066C90
Object_141066C90* sub_0000000141066C90(Object_141066C90* pThis, unsigned int nFlags)
{
    pThis->tPart.~Part_141066C90();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
