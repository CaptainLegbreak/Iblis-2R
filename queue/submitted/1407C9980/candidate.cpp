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

struct InnerA_1407C9980
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~InnerA_1407C9980()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

struct InnerB_1407C9980
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~InnerB_1407C9980()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_1407C9980
{
    void* p00;
    InnerA_1407C9980 tA;
    InnerB_1407C9980 tB;
};

// 0x00000001407C9980
Outer_1407C9980* sub_00000001407C9980(Outer_1407C9980* pObj)
{
    pObj->~Outer_1407C9980();
    IAllocator* pAlloc = GetAllocator();
    if (pObj)
        pAlloc->Free(pObj);
    return pObj;
}
