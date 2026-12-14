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

struct D2Object140A16E50Strc;
void sub_0000000140A16E50(D2Object140A16E50Strc* pObject);   // 0x0000000140A16E50
void sub_0000000140A17520(char* pThis);   // 0x0000000140A17520
extern const char g_0000000141762FC8[];   // 0x0000000141762FC8
extern const char g_0000000141762FF8[];   // 0x0000000141762FF8
extern const char g_000000014173CBA8[];   // 0x000000014173CBA8

struct Object_140A15B70
{
    const void* pVtbl;          // 0x00
    const void* pMemberVtbl;    // 0x08
};

// Scalar deleting destructor (compiler-made in the original): sets this class's vtables, destroys the member at +0x08,
// resets to the base vtable, then frees the object when asked to.
// 0x0000000140A15B70
Object_140A15B70* sub_0000000140A15B70(Object_140A15B70* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141762FC8;
    pObject->pMemberVtbl = g_0000000141762FF8;
    sub_0000000140A17520(reinterpret_cast<char*>(&pObject->pMemberVtbl));
    sub_0000000140A16E50(reinterpret_cast<D2Object140A16E50Strc*>(&pObject->pMemberVtbl));
    pObject->pVtbl = g_000000014173CBA8;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
