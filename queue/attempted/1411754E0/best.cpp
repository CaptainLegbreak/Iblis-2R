struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Value_1410F4EE0
{
    Value_1410F4EE0()
    {
        pVtable = g_00000001417CBD98;
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        nFlags = 0;
    }

    void** pVtable;
    void* pData;
    int nFlags;
    int nSize;
    int nCapacity;
};

// 0x00000001411754E0
Value_1410F4EE0* sub_00000001411754E0()
{
    void* pMemory = GetAllocator()->Alloc(sizeof(Value_1410F4EE0), 16);
    Value_1410F4EE0* pValue = nullptr;
    if (pMemory)
        pValue = new (pMemory) Value_1410F4EE0();
    return pValue;
}
