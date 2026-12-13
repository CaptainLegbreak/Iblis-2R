// A scalar deleting destructor entered through the secondary base at +0x88 (compiler-made, written out).
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_141358080;
void sub_0000000141356F40(Object_141358080* pThis);   // 0x0000000141356F40

inline Object_141358080* Delete(Object_141358080* pObject, unsigned int nFlags)
{
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
        {
            pAllocator->Free(pObject);
        }
    }
    return pObject;
}

// 0x0000000141358080
Object_141358080* sub_0000000141358080(char* pBase, unsigned int nFlags)
{
    Object_141358080* pThis = reinterpret_cast<Object_141358080*>(pBase - 0x88);
    sub_0000000141356F40(pThis);
    return Delete(pThis, nFlags);
}
