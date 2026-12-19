// Ported by tools/clone_port.py from the verified 0x000000014118B330 (sub_000000014118B330): the same code once relocations are masked.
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

extern const char g_00000001417D1BC0[];   // 0x00000001417D1BC0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_00000001411B7740(void* p0);   // 0x00000001411B7740
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x00000001411B7640
void* sub_00000001411B7640(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001417D1BC0;
    sub_00000001411B7740(pObject);
    sub_0000000140A7CCF0(reinterpret_cast<char*>(pObject) + 0x8);
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_000000014176C5F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
