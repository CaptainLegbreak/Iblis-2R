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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Array_140933120;
void sub_0000000140933120(Array_140933120* pArray);   // 0x0000000140933120

struct Deletable_140932C60
{
    virtual void DeletingDtor(unsigned int nFlags);
};

struct Holder_140932C60
{
    Deletable_140932C60* pObject;           // 0x00
    Array_140933120* pArray;                // 0x08
};

// Deleter: destroys and frees the holder's array, deletes its object, then frees the holder.
// 0x140932C60
void sub_0000000140932C60(void* pContext, Holder_140932C60* pHolder)
{
    if (!pHolder)
        return;
    if (Array_140933120* pArray = pHolder->pArray)
    {
        sub_0000000140933120(pArray);
        GetAllocator()->Free(pArray);
    }
    if (pHolder->pObject)
        pHolder->pObject->DeletingDtor(1);
    GetAllocator()->Free(pHolder);
}
