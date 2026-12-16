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

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1410EA050;
void sub_00000001410EA050(Object_1410EA050* pObject);   // 0x00000001410EA050

struct Buffer_1410EAF60
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_1410EAF60()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Owner_1410EAF60
{
    char aUnknown00[0x10];
    char aObject[0x70 - 0x10];              // 0x10, an Object_1410EA050
    Buffer_1410EAF60 tBuffer;               // 0x70
};

// Deleting destructor: frees the buffer (unless borrowed), destroys the object at +0x10, and with bit 0 of the
// flags returns the owner to the default allocator.
// 0x00000001410EAF60
Owner_1410EAF60* sub_00000001410EAF60(Owner_1410EAF60* pThis, unsigned nFlags)
{
    Object_1410EA050* pObject = (Object_1410EA050*)pThis->aObject;
    Buffer_1410EAF60* pBuffer = &pThis->tBuffer;
    pBuffer->~Buffer_1410EAF60();
    sub_00000001410EA050(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
