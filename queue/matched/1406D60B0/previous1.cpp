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

void sub_0000000140663DD0(void* pObject);   // 0x0000000140663DD0
// iblis: differs called as the destructor of the pointed-to object with only that object; the other three parameters of the tree form are not set up by this caller

// Destroys and frees every object in the pointer range [ppFirst, ppLast).
// 0x00000001406D60B0
void sub_00000001406D60B0(void** ppFirst, void** ppLast)
{
    for (; ppFirst != ppLast; ++ppFirst)
    {
        void* pObject = *ppFirst;
        if (pObject)
        {
            sub_0000000140663DD0(pObject);
            GetAllocator()->Free(pObject);
        }
    }
}
