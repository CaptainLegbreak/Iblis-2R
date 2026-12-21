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
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
extern const char g_0000000141776978[];   // 0x0000000141776978
struct Buffer_140B22330
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};
struct Object_140B22330
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x88];
    Buffer_140B22330 tFirst;                // 0x90
    char aUnkA8[0x10];
    Buffer_140B22330 tSecond;               // 0xB8
};
void sub_0000000140B23EB0(Object_140B22330* pObject) noexcept;   // 0x0000000140B23EB0
inline void Release_140B22330(Buffer_140B22330* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
// 0x0000000140B22330
Object_140B22330* sub_0000000140B22330(Object_140B22330* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141776978;
    Release_140B22330(&pObject->tSecond);
    Release_140B22330(&pObject->tFirst);
    sub_0000000140B23EB0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
