struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Buffer_141102CC0
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_141102CC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Member_141102CC0;
void sub_00000001407C28C0(Member_141102CC0* pMember);   // 0x00000001407C28C0
// iblis: differs this unit's own view of the types; same registers and sizes

// A member with a destructor of its own.
struct Head_141102CC0
{
    char aData[0x80];

    ~Head_141102CC0() { sub_00000001407C28C0((Member_141102CC0*)this); }
};

// The part destroyed as a whole: a buffer behind that member.
struct Part_141102CC0
{
    Head_141102CC0 tHead;                    // 0x00
    Buffer_141102CC0 tBuffer;     // 0x80
};

struct Object_141102CC0
{
    char unk0x00[0x10];
    Part_141102CC0 tPart;         // 0x10
};

// Scalar deleting destructor (compiler-made in the original): destroys the part, then frees the object when asked to.
// 0x0000000141102CC0
Object_141102CC0* sub_0000000141102CC0(Object_141102CC0* pThis, unsigned int nFlags)
{
    pThis->tPart.~Part_141102CC0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
