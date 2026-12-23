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

struct Node_140A2CE50;
struct Tree_140A2CE50
{
    void Erase(Node_140A2CE50* pNode);   // 0x0000000140A2CE50
};
extern const char g_00000001417320E0[];   // 0x00000001417320E0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140A201C0
void* sub_0000000140A201C0(void* pObject, unsigned int nFlags)
{
    ((Tree_140A2CE50*)(reinterpret_cast<char*>(pObject) + 0x50))->Erase((Node_140A2CE50*)(*reinterpret_cast<void**>(reinterpret_cast<char*>(pObject) + 0x50)));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject) + 0x20) = g_00000001417320E0;
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417320E0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
