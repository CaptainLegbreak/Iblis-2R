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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct TaggedSlot14007E4D0;
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
extern const char g_000000014164ABA8[];   // 0x000000014164ABA8

struct Array_140498DA0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void FreeArray_140498DA0(Array_140498DA0* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Object_140498DA0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x30];                     // 0x18
    Array_140498DA0 tArray;                 // 0x48
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, frees the array at +0x48 when it owns
// its storage, destroys the member at +0x18, then frees the object when asked to.
// 0x0000000140498DA0
Object_140498DA0* sub_0000000140498DA0(Object_140498DA0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_000000014164ABA8;
    FreeArray_140498DA0(&pObject->tArray);
    sub_000000014007E4D0(reinterpret_cast<TaggedSlot14007E4D0*>(pObject->tMember));
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
