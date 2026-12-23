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

struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
extern const char g_0000000141717530[];   // 0x0000000141717530

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000141343B70
void* sub_0000000141343B70(void* pObject, unsigned int nFlags)
{
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x88));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x78));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x68));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x58));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x48));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x38));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x28));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x18));
    sub_000000014131F210((Owner_000000014131F210*)(reinterpret_cast<char*>(pObject) + 0x8));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141717530;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
