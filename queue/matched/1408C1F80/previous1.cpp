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
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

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

struct Buffer_1408C1F80
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the buffer is not owned

    ~Buffer_1408C1F80()
    {
        if (nCapacity >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator*>(&g_0000000141D0CEA0)->Free(pData);
            pData = 0;
        }
    }
};

struct Base_1408C1F80
{
    char aUnknown[0x60];                    // 0x00

    ~Base_1408C1F80();   // 0x0000000140064A40
};

struct Object_1408C1F80 : Base_1408C1F80
{
    Buffer_1408C1F80 buffer;                // 0x60

    static void operator delete(void* pMemory)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

// Scalar deleting destructor: frees the owned buffer through the shared allocator, runs the base destructor, then
// frees the object itself when bit 0 of the flags is set.
// 0x00000001408C1F80
Object_1408C1F80* sub_00000001408C1F80(Object_1408C1F80* pObject, unsigned int nFlags)
{
    pObject->~Object_1408C1F80();
    if (nFlags & 1)
        Object_1408C1F80::operator delete(pObject);
    return pObject;
}
