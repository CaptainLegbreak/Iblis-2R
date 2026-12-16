// Allocates an object from the default allocator and constructs it: an inline-buffer string and an empty array.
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern void* g_000000014180BB18[];   // 0x000000014180BB18

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_14140BC20
{
    void** pVtbl;                           // 0x00
    char* pText;                            // 0x08
    unsigned long long nLength;             // 0x10
    unsigned long long nCapacity;           // 0x18
    char aInline[0x10];                     // 0x20
    void* pFirst;                           // 0x30
    void* pLast;                            // 0x38
    void* pEnd;                             // 0x40
    int nCount;                             // 0x48
};

inline Object_14140BC20* Construct_14140BC20(Object_14140BC20* pObject)
{
    pObject->nLength = 0;
    pObject->pVtbl = g_000000014180BB18;
    pObject->pText = pObject->aInline;
    pObject->nCapacity = 0x800000000000000Full;
    pObject->pText[0] = 0;
    pObject->pFirst = 0;
    pObject->pLast = 0;
    pObject->pEnd = 0;
    pObject->nCount = 0;
    return pObject;
}

// 0x000000014140BC20
Object_14140BC20* sub_000000014140BC20()
{
    Object_14140BC20* pObject = (Object_14140BC20*)GetAllocator()->Alloc(0x50, 0x10);
    return pObject ? Construct_14140BC20(pObject) : 0;
}
