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

struct Owner_140EEC4F0;
void sub_0000000140EEC4F0(Owner_140EEC4F0* pOwner);   // 0x0000000140EEC4F0
void sub_00000001407E9A20(void* p0);   // 0x00000001407E9A20
extern const char g_00000001417AEA48[];   // 0x00000001417AEA48
extern const char g_0000000141718768[];   // 0x0000000141718768

// Scalar deleting destructor (compiler-made in the original): destroys the members at +0x30 and +0xF0, resets to
// the base vtable, then frees the object when asked to.
// 0x0000000140EE9180
void* sub_0000000140EE9180(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417AEA48;
    sub_0000000140EEC4F0(reinterpret_cast<Owner_140EEC4F0*>(reinterpret_cast<char*>(pObject) + 0x30));
    sub_00000001407E9A20(reinterpret_cast<char*>(pObject) + 0xF0);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141718768;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
