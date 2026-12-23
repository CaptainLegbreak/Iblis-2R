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

struct List_14064F090;
void sub_000000014064F090(List_14064F090* pThis);   // 0x000000014064F090
void Member_140079D20(char* pMember);   // 0x0000000140085E30
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x000000014064F020
void* sub_000000014064F020(void* pObject, unsigned int nFlags)
{
    sub_000000014064F090((List_14064F090*)(reinterpret_cast<char*>(pObject) + 0x30));
    Member_140079D20(reinterpret_cast<char*>(pObject) + 0x10);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
