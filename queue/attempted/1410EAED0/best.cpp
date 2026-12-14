struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
inline void Delete(void* p)
{
    IAllocator* pAllocator = GetAllocator();
    if (p)
        pAllocator->Free(p);
}
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Scalar deleting destructor: frees the owned buffer at 0x18 (its capacity at 0x28 is negative when not owned), then
// frees the object when bit 0 is set.
// 0x00000001410EAED0
void* sub_00000001410EAED0(void* pObject, unsigned int nFlags)
{
    if (*reinterpret_cast<volatile long long*>(static_cast<char*>(pObject) + 0x28) >= 0)
    {
        void* pData = *reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x18);
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (nFlags & 1)
        Delete(pObject);
    return pObject;
}
