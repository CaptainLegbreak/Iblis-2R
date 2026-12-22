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

struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

// A buffer that owns its memory unless its capacity is negative.
struct Buffer_14143B1B0
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

struct Table_14143B1B0
{
    Buffer_14143B1B0 tBuffer;           // 0x00
    char aUnknown18[0x10];
};

struct Lists_14143B1B0
{
    char aFirst[0x18];                  // 0x00
    char aSecond[0x18];                 // 0x18
};

struct Object_14143B1B0
{
    Table_14143B1B0 aTables[3];         // 0x00
    Buffer_14143B1B0 aBuffers[3];       // 0x78
    Lists_14143B1B0* pLists;            // 0xC0
};

// Destroys the object's members: the owned list pair, then three buffers that are cleared and three tables.
// 0x000000014143B1B0
void sub_000000014143B1B0(Object_14143B1B0* pThis)
{
    if (Lists_14143B1B0* pLists = pThis->pLists)
    {
        sub_000000014005CC30((Array_14005CC30*)pLists->aSecond);
        sub_000000014005CC30((Array_14005CC30*)pLists->aFirst);
        GetAllocator()->Free(pLists);
    }
    pThis->aBuffers[2].Release();
    pThis->aBuffers[1].Release();
    pThis->aBuffers[0].Release();
    pThis->aTables[2].tBuffer.FreeData();
    pThis->aTables[1].tBuffer.FreeData();
    pThis->aTables[0].tBuffer.FreeData();
}
