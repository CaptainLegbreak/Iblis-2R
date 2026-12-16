struct Array_14005CC30;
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

struct DynArray;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30
extern const char g_0000000141718768[];   // 0x0000000141718768

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x000000014138BF80
void* sub_000000014138BF80(void* pObject, unsigned int nFlags)
{
    sub_000000014005CC30(reinterpret_cast<Array_14005CC30*>(reinterpret_cast<DynArray*>(reinterpret_cast<char*>(pObject) + 0x8)));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141718768;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
