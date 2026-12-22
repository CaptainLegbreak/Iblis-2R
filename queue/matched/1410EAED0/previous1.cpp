// Ported by tools/clone_port.py from the verified 0x00000001404E9B00 (sub_00000001404E9B00): the same code once relocations are masked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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

struct Buffer_1404E9B00
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_1404E9B00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1404E9B00
{
    char unk0x00[0x18];
    Buffer_1404E9B00 tBuffer;     // 0x18
};

// Scalar deleting destructor (compiler-made in the original): releases the buffer, then frees the object when asked to.
// 0x00000001410EAED0
Object_1404E9B00* sub_00000001410EAED0(Object_1404E9B00* pThis, unsigned int nFlags)
{
    pThis->tBuffer.~Buffer_1404E9B00();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
