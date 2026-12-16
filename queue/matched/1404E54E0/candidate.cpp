struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct TaggedSlot14008DC40;
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
extern const char g_0000000141737690[];   // 0x0000000141737690

struct Array_1404E54E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void FreeArray_1404E54E0(Array_1404E54E0* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Object_1404E54E0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x30];                     // 0x18
    Array_1404E54E0 tArray;                 // 0x48
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, frees the array at +0x48 when it owns
// its storage, destroys the member at +0x18, then frees the object when asked to.
// 0x00000001404E54E0
Object_1404E54E0* sub_00000001404E54E0(Object_1404E54E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141737690;
    FreeArray_1404E54E0(&pObject->tArray);
    sub_000000014008DC40(reinterpret_cast<TaggedSlot14008DC40*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
