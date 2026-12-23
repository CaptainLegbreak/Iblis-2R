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

void Member_140079D20(char* pMember);   // 0x0000000140085E30
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites
extern void* g_00000001417743D0[];   // 0x00000001417743D0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x000000014130BDD0
void* sub_000000014130BDD0(void* pObject, unsigned int nFlags)
{
    Member_140079D20(reinterpret_cast<char*>(reinterpret_cast<char*>(pObject) + 0x10));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = (const char*)g_00000001417743D0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
