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

struct Array_140EE3690;
void sub_0000000140EE3690(Array_140EE3690* pArray);   // 0x0000000140EE3690
extern const char g_00000001417B9490[];   // 0x00000001417B9490

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140FC6790
void* sub_0000000140FC6790(void* pObject, unsigned int nFlags)
{
    sub_0000000140EE3690((Array_140EE3690*)(reinterpret_cast<char*>(pObject) + 0x68));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417B9490;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
