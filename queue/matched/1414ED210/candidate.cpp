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

struct Tree;
void sub_00000001401046B0(Tree* p0);   // 0x00000001401046B0
void sub_00000001414DFAF0(void* p0, void* p1);   // 0x00000001414DFAF0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001414ED210
void* sub_00000001414ED210(void* pObject, unsigned int nFlags)
{
    sub_00000001401046B0(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x1B0));
    sub_00000001401046B0(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x160));
    sub_00000001401046B0(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0x110));
    sub_00000001401046B0(reinterpret_cast<Tree*>(reinterpret_cast<char*>(pObject) + 0xC0));
    void** ppMember18 = reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x18);
    sub_00000001414DFAF0(ppMember18, *ppMember18);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
