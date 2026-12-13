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

void sub_00000001412BF7F0(void* pObject);   // 0x00000001412BF7F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417F5A38[];   // 0x00000001417F5A38
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Object_1412BF770
{
    const void* pVtbl;                      // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor (compiler-made in the original): runs the class's destructor body, destroys the member
// at +0x08, drops to the base vtable, then frees the object when asked to.
// 0x00000001412BF770
Object_1412BF770* sub_00000001412BF770(Object_1412BF770* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417F5A38;
    sub_00000001412BF7F0(pObject);
    sub_0000000140A7CCF0(&pObject->pMember);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
