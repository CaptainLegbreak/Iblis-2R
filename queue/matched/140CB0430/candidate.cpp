struct Object_0000000140CAA430;
void sub_0000000140CAA430(Object_0000000140CAA430* pThis);   // 0x0000000140CAA430
void sub_000000014066E3D0(char* pThis);   // 0x000000014066E3D0
// iblis: differs the tree defines it as the base destructor; called here as a plain function on the base part
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
#define g_Allocator_140CB0430 (*reinterpret_cast<IAllocator_00000001415B6610*>((char*)&g_0000000141A87F18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A vector whose storage may be borrowed (the top bit of the capacity).
struct Vector_140CB0430
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    ~Vector_140CB0430()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vectors_140CB0430
{
    Vector_140CB0430 tVector198;    // 0x198
    char pad1B0[0x10];
    Vector_140CB0430 tVector1C0;    // 0x1C0
    char pad1D8[0x10];
    Vector_140CB0430 tVector1E8;    // 0x1E8
    char pad200[0x10];
    Vector_140CB0430 tVector210;    // 0x210
    char pad228[0x200];
    char aMember428[0x50];                  // 0x428 (destroyed by 140CAA430)
};

struct Object_140CB0430
{
    char aBase[0x170];                      // 0x000 (destroyed by 14066E3D0)
    char pad170[0x28];
    Vectors_140CB0430 tVectors;             // 0x198
};

// Scalar deleting destructor: frees the four vectors (last first), destroys the base, then frees the
// 0x478-byte object when asked (sized when flag 4 is set).
// 0x0000000140CB0430
Object_140CB0430* sub_0000000140CB0430(Object_140CB0430* pThis, unsigned int nFlags)
{
    sub_0000000140CAA430((Object_0000000140CAA430*)pThis->tVectors.aMember428);
    pThis->tVectors.~Vectors_140CB0430();
    sub_000000014066E3D0((char*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140CB0430.Free(pThis);
        else
            sub_000000014005F410(pThis, 0x478);
    }
    return pThis;
}
