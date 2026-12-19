// Scalar deleting destructor: frees the owned buffer at 0x10, falls back to the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0


extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern const char g_00000001417BD4C8[];   // 0x00000001417BD4C8
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Buffer_1410E9050
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: storage not owned

    ~Buffer_1410E9050()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_1410E9050
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    Buffer_1410E9050 tBuffer;               // 0x10
};

// 0x00000001410E9050
Object_1410E9050* sub_00000001410E9050(Object_1410E9050* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BD4C8;
    pObject->tBuffer.~Buffer_1410E9050();
    pObject->pVtbl = g_00000001417320E0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_0000000141F2E780;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            pAllocator = (IAllocator*)&g_0000000141F2E6B8;
            g_0000000141F2E780 = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    return pObject;
}
