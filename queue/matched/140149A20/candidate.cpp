struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs the map and the unread argument are only passed on here, their classes are not needed
extern void* g_0000000141DEBD48;   // 0x0000000141DEBD48
extern void* g_0000000141DEBD50;   // 0x0000000141DEBD50
extern void* g_0000000141DEBD40;   // 0x0000000141DEBD40
extern void* g_0000000141DEBD60;   // 0x0000000141DEBD60
extern void* g_0000000141DEBD28[];   // 0x0000000141DEBD28
extern void* g_0000000141DEBD30;   // 0x0000000141DEBD30
extern void* g_0000000141DEBD38;   // 0x0000000141DEBD38
extern void* g_0000000141DEBD58;   // 0x0000000141DEBD58

// Frees the pending text and clears the context's value, when the handle is set.
static __forceinline void Drop(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
        g_0000000141DEBE58 = nullptr;
        unsigned long long nValue = 0;
        sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
        pHandle = nullptr;
    }
}

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

inline IAllocator_415AEB00* GetHeap()
{
    sub_000000014075F1C0();
    return &allocator;
}

struct Buffer_140149A20
{
    void* pData;                            // 0x00

    ~Buffer_140149A20()
    {
        IAllocator_415AEB00* pHeap = GetHeap();
        if (pData)
            pHeap->Free(pData);
    }
};
extern Buffer_140149A20* g_0000000141DEBD08;   // 0x0000000141DEBD08
extern Buffer_140149A20* g_0000000141DEBD10;   // 0x0000000141DEBD10

inline void Delete(Buffer_140149A20* pBuffer)
{
    if (pBuffer)
    {
        pBuffer->~Buffer_140149A20();
        GetHeap()->Free(pBuffer);
    }
}

// Frees the window's two buffers and drops the pending text of each of its eight handles.
// 0x0000000140149A20
void sub_0000000140149A20()
{
    Delete(g_0000000141DEBD08);
    Delete(g_0000000141DEBD10);
    g_0000000141DEBD08 = nullptr;
    g_0000000141DEBD10 = nullptr;
    Drop(g_0000000141DEBD28[0]);
    Drop(g_0000000141DEBD30);
    Drop(g_0000000141DEBD38);
    Drop(g_0000000141DEBD40);
    Drop(g_0000000141DEBD58);
    Drop(g_0000000141DEBD60);
    Drop(g_0000000141DEBD48);
    Drop(g_0000000141DEBD50);
}
