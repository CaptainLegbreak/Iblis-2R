// Scalar deleting destructor shape: frees the byte vector at 0x10, deletes the owned object at 0x08, and when asked
// gives the object itself back to the default allocator.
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

struct Owned_1414B6120
{
    virtual void Slot0();
    virtual ~Owned_1414B6120();
};

struct Object_1414B6120
{
    const void* pVtbl;            // 0x00
    Owned_1414B6120* pOwned;      // 0x08
    char* pBegin;                 // 0x10
    char* pEnd;                   // 0x18
    char* pCapacity;              // 0x20
};

// 0x00000001414B6120
Object_1414B6120* sub_00000001414B6120(Object_1414B6120* pThis, unsigned int nFlags)
{
    if (pThis->pBegin)
    {
        sub_00000001407C3A90(pThis->pBegin, pThis->pCapacity - pThis->pBegin);
        pThis->pBegin = 0;
        pThis->pEnd = 0;
        pThis->pCapacity = 0;
    }
    delete pThis->pOwned;
    if (nFlags & 1)
    {
        GetAllocator()->Free(pThis);
    }
    return pThis;
}
