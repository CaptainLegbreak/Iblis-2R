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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct HICON__;
typedef HICON__* HCURSOR;
extern "C" __declspec(dllimport) int __stdcall DestroyCursor(HCURSOR hCursor);   // 0x00000001415DCED8

struct CursorArray_140BB6990
{
    HCURSOR* pData;            // 0x00
    unsigned long long nCount; // 0x08
    long long nCapacity;       // 0x10, negative when the storage is not owned
};

// Destroys every cursor in the array, frees its storage when owned, then frees the array itself.
// 0x0000000140BB6990
void sub_0000000140BB6990(CursorArray_140BB6990* pArray)
{
    for (HCURSOR* pCursor = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pCursor != pEnd; ++pCursor)
        DestroyCursor(*pCursor);
    if (pArray->nCapacity >= 0)
    {
        HCURSOR* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = nullptr;
    }
    GetAllocator()->Free(pArray);
}
