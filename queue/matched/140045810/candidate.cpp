// iblis: std:c++17
struct IAllocator_415AEB00;
typedef void* (*AllocFn_140045810)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
typedef void (*FreeFn_140045810)(IAllocator_415AEB00* pAllocator, void* pMemory);
struct AllocatorVtbl_140045810
{
    void* pSlot0;
    AllocFn_140045810 pfnAlloc;   // 0x08
    void* pSlot2;
    void* pSlot3;
    FreeFn_140045810 pfnFree;     // 0x20
};
struct IAllocator_415AEB00
{
    AllocatorVtbl_140045810* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A one-element list of ids that starts out holding a single zero, with an index of -1.
struct CursorSet_140B3BFF0
{
    unsigned long long* pData;     // 0x00
    unsigned long long nSize;      // 0x08
    unsigned long long nCapacity;  // 0x10, the top bit marks a buffer that is not owned
    int nIndex;                    // 0x18

    CursorSet_140B3BFF0()
        : pData(nullptr), nSize(0), nCapacity(0)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_140045810 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        pData = static_cast<unsigned long long*>(pfnAlloc(pAllocator, 8, 0x10));
        nCapacity = 1;
        pData[0] = 0;
        nSize = 1;
        nIndex = -1;
    }

    ~CursorSet_140B3BFF0()
    {
        if (static_cast<long long>(nCapacity) >= 0)
        {
            unsigned long long* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
            pData = nullptr;
        }
    }
};

extern CursorSet_140B3BFF0* g_0000000141D64510;   // 0x0000000141D64510

inline CursorSet_140B3BFF0& GetIdList_140045810()
{
    static CursorSet_140B3BFF0 s_tList;
    return s_tList;
}

// Builds the shared id list on first use and publishes its address.
// 0x0000000140045810
void sub_0000000140045810()
{
    g_0000000141D64510 = &GetIdList_140045810();
}
