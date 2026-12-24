void sub_00000001400E8000(void* pObject);   // 0x00000001400E8000
// iblis: differs the tree types it as the tree it destroys; called here on the member
void sub_0000000140603E40(void* pObject);   // 0x0000000140603E40
// iblis: differs the tree defines it as the panel destructor; called here as a plain function on the base part
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
#define g_Allocator_140C4B680 (*reinterpret_cast<IAllocator_0000000141527E90*>((char*)&g_0000000141998D18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_140C4B680
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_140C4B680()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Vectors_140C4B680
{
    Vector_140C4B680 tVector590;    // 0x590
    char pad5A8[0x10];
    Vector_140C4B680 tVector5B8;    // 0x5B8
    char pad5D0[0x10];
    Vector_140C4B680 tVector5E0;    // 0x5E0
    char pad5F8[0x10];
    Vector_140C4B680 tVector608;    // 0x608
    char pad620[0x310];
    char aMember930[0x28];                  // 0x930 (destroyed by 1400E8000)
};

struct Object_140C4B680
{
    char aBase[0x590];                      // 0x000 (destroyed by 140603E40)
    Vectors_140C4B680 tVectors;             // 0x590
};

// Scalar deleting destructor: frees the four vectors (last first), destroys the base, then frees the
// 0x958-byte object when asked (sized when flag 4 is set).
// 0x0000000140C4B680
Object_140C4B680* sub_0000000140C4B680(Object_140C4B680* pThis, unsigned int nFlags)
{
    sub_00000001400E8000(pThis->tVectors.aMember930);
    pThis->tVectors.~Vectors_140C4B680();
    sub_0000000140603E40(pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140C4B680.Free(pThis);
        else
            sub_0000000140063C80(pThis, 0x958);
    }
    return pThis;
}
