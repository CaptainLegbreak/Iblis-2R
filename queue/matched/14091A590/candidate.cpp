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

struct List_14081A090;
void sub_000000014081A090(List_14081A090* pList);   // 0x000000014081A090
void Member_14006EFD0(char* pMember);   // 0x0000000140077120
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x000000014091A590
void* sub_000000014091A590(void* pObject, unsigned int nFlags)
{
    sub_000000014081A090((List_14081A090*)(reinterpret_cast<char*>(pObject) + 0x30));
    Member_14006EFD0(reinterpret_cast<char*>(pObject) + 0x10);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
