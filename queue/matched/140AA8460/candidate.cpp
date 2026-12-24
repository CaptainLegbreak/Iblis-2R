// iblis: eh:sc
// Scalar deleting destructor: frees the two owned buffers, runs the base destructor, then returns the object to
// the default allocator when asked to.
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60() noexcept;   // 0x0000000140B3AC60
extern const char g_0000000141689760[];   // 0x0000000141689760
struct Buffer_140AA8460
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Object_140AA9FE0
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x88];
    Buffer_140AA8460 tFirst;                // 0x90
    char aUnkA8[0x10];
    Buffer_140AA8460 tSecond;               // 0xB8
};
void sub_0000000140AA9FE0(Object_140AA9FE0* pObject) noexcept;   // 0x0000000140AA9FE0
inline void Release_140AA8460(Buffer_140AA8460* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
// 0x0000000140AA8460
Object_140AA9FE0* sub_0000000140AA8460(Object_140AA9FE0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141689760;
    Release_140AA8460(&pObject->tSecond);
    Release_140AA8460(&pObject->tFirst);
    sub_0000000140AA9FE0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
