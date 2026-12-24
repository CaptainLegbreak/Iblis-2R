struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

// A buffer that owns its memory unless its capacity is negative.
struct Buffer_1413AC380
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

struct Table_1413AC380
{
    Buffer_1413AC380 tBuffer;           // 0x00
    char aUnknown18[0x10];
};

struct Lists_1413AC380
{
    char aFirst[0x18];                  // 0x00
    char aSecond[0x18];                 // 0x18
};

struct Object_1413AC380
{
    Table_1413AC380 aTables[3];         // 0x00
    Buffer_1413AC380 aBuffers[3];       // 0x78
    Lists_1413AC380* pLists;            // 0xC0
};

// Destroys the object's members: the owned list pair, then three buffers that are cleared and three tables.
// 0x00000001413AC380
void sub_00000001413AC380(Object_1413AC380* pThis)
{
    if (Lists_1413AC380* pLists = pThis->pLists)
    {
        sub_000000014005CC40((Array_14005CC40*)pLists->aSecond);
        sub_000000014005CC40((Array_14005CC40*)pLists->aFirst);
        GetAllocator()->Free(pLists);
    }
    pThis->aBuffers[2].Release();
    pThis->aBuffers[1].Release();
    pThis->aBuffers[0].Release();
    pThis->aTables[2].tBuffer.FreeData();
    pThis->aTables[1].tBuffer.FreeData();
    pThis->aTables[0].tBuffer.FreeData();
}
