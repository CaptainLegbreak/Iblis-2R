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

extern const char g_000000014166CAD8[];   // 0x000000014166CAD8

struct Array_1407E4EC0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void FreeArray_1407E4EC0(Array_1407E4EC0* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct Object_1407E4EC0
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x28];                      // 0x08
    Array_1407E4EC0 tArray;                 // 0x30
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, frees the array at +0x30 when it owns
// its storage, then frees the object when asked to.
// 0x00000001407E4EC0
Object_1407E4EC0* sub_00000001407E4EC0(Object_1407E4EC0* pObject, unsigned int nFlags)
{ Object_1407E4EC0* c_pObject = pObject; Object_1407E4EC0*& l_pObject = c_pObject;
    l_pObject->pVtbl = g_000000014166CAD8;
    FreeArray_1407E4EC0(&l_pObject->tArray);
    if (nFlags & 1)
    {
        GetAllocator()->Free(l_pObject);
    }
    return l_pObject;
}
