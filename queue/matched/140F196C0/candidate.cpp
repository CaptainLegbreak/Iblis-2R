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

extern const char g_00000001416C95A0[];   // 0x00000001416C95A0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* p0);   // 0x000000014077BBD0

// Scalar deleting destructor (compiler-made in the original): runs the destructor body, then frees the object when
// asked to.
// 0x0000000140F196C0
void* sub_0000000140F196C0(void* pObject, unsigned int nFlags)
{
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_00000001416C95A0;
    sub_0000000140778900((RefArray_140778900*)(reinterpret_cast<char*>(pObject) + 0x68));
    sub_0000000140778900((RefArray_140778900*)(reinterpret_cast<char*>(pObject) + 0x50));
    *reinterpret_cast<const void**>(reinterpret_cast<char*>(pObject)) = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<char*>(pObject) + 0x18);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
