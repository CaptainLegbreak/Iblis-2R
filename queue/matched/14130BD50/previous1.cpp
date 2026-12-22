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

void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs the destructor takes only its object; the four-argument declarations come from other call sites
// The retail linker folded two identical vtables onto one address; the code still loads each separately.
extern const char g_00000001417743D0[];   // 0x00000001417743D0
extern const char g_00000001417743D0_Second[];   // 0x00000001417743D0

struct Object_14130BD50
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x08];
    const void* pSecondVtbl;                // 0x10
    char _unk0x18[0x08];
    char tMember[0x20];                     // 0x20
};

// Scalar deleting destructor (compiler-made in the original): destroys the member at +0x20, sets both vtables to
// the base one, then frees the object when asked to.
// 0x000000014130BD50
Object_14130BD50* sub_000000014130BD50(Object_14130BD50* pObject, unsigned int nFlags)
{
    sub_0000000140085E30(pObject->tMember);
    pObject->pSecondVtbl = g_00000001417743D0_Second;
    pObject->pVtbl = g_00000001417743D0;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
