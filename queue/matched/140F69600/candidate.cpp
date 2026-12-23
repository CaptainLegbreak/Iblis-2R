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

extern void* g_00000001417B0D70[];   // 0x00000001417B0D70
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
struct Object_140F65BF0;
void sub_0000000140F65BF0(Object_140F65BF0* pThis);   // 0x0000000140F65BF0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140F69600
void* sub_0000000140F69600(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417B0D70;
    sub_00000001407E9A20((RefArray_1407E9A20*)(reinterpret_cast<char*>(pObject) + 0x70));
    sub_0000000140F65BF0((Object_140F65BF0*)pObject);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
