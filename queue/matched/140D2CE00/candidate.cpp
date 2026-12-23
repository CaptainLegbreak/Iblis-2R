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
#define g_Allocator_140D2CE00 (*reinterpret_cast<IAllocator_00000001415B6610*>((char*)&g_0000000141A87F18))

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_140D2CE00
{
    char aData[0x28];
    ~Item_140D2CE00();   // 0x000000014005CBF0
};

struct Items_140D2CE00
{
    Item_140D2CE00 a[3];
};

struct Object_140D2CE00
{
    char aBase[0x170];                      // 0x000 (destroyed by 14066E3D0)
    void* pText;                            // 0x170
    char pad178[8];
    long long nTextCapacity;                // 0x180 (negative: buffer not owned)
    char pad188[0x10];
    bool bHasText;                          // 0x198
    char pad199[7];
    Items_140D2CE00 tItems;                 // 0x1A0
};

// Scalar deleting destructor: destroys the three items (last first), the optional text, the base, then frees the
// 0x218-byte object when asked (sized when flag 4 is set).
// 0x0000000140D2CE00
Object_140D2CE00* sub_0000000140D2CE00(Object_140D2CE00* pThis, unsigned int nFlags)
{
    pThis->tItems.~Items_140D2CE00();
    if (pThis->bHasText)
    {
        if (pThis->nTextCapacity >= 0)
        {
            void* pText = pThis->pText;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
    pThis->bHasText = false;
    sub_000000014066E3D0((char*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            g_Allocator_140D2CE00.Free(pThis);
        else
            sub_000000014005F410(pThis, 0x218);
    }
    return pThis;
}
