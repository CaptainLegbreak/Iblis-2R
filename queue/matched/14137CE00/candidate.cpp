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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern void* g_000000014171EBF0[];   // 0x000000014171EBF0

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Object_14137CE00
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

inline Object_14137CE00* Construct_14137CE00(Object_14137CE00* pObject)
{
    pObject->nLength = 0;
    pObject->pVtbl = g_000000014171EBF0;
    pObject->pText = pObject->aInline;
    pObject->nCapacity = 0x800000000000000Full;
    pObject->pText[0] = 0;
    pObject->pFirst = 0;
    pObject->pLast = 0;
    pObject->pEnd = 0;
    pObject->nCount = 0;
    return pObject;
}

// 0x000000014137CE00
Object_14137CE00* sub_000000014137CE00()
{
    Object_14137CE00* pObject = (Object_14137CE00*)GetAllocator()->Alloc(0x50, 0x10);
    return pObject ? Construct_14137CE00(pObject) : 0;
}
