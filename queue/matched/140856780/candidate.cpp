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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_00000001417598E0[];   // 0x00000001417598E0

struct Array_140856780
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

inline void FreeArray_140856780(Array_140856780* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}

struct Object_140856780
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x18];                      // 0x08
    Array_140856780 tArray;                 // 0x20
};

// Scalar deleting destructor (compiler-made in the original): resets the vtable, frees the array at +0x20 when it owns
// its storage, then frees the object when asked to.
// 0x0000000140856780
Object_140856780* sub_0000000140856780(Object_140856780* pObject, unsigned int nFlags)
{ Object_140856780* c_pObject = pObject; Object_140856780*& l_pObject = c_pObject;
    l_pObject->pVtbl = g_00000001417598E0;
    FreeArray_140856780(&l_pObject->tArray);
    if (nFlags & 1)
    {
        GetAllocator()->Free(l_pObject);
    }
    return l_pObject;
}
