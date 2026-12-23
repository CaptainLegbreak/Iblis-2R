struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
// iblis: differs the map and the unread argument are only passed on here, their classes are not needed
extern void* g_0000000141EDAFB8;   // 0x0000000141EDAFB8
extern void* g_0000000141EDAFC0;   // 0x0000000141EDAFC0
extern void* g_0000000141EDAFB0;   // 0x0000000141EDAFB0
extern void* g_0000000141EDAFD0;   // 0x0000000141EDAFD0
extern void* g_0000000141EDAF98[];   // 0x0000000141EDAF98
extern void* g_0000000141EDAFA0;   // 0x0000000141EDAFA0
extern void* g_0000000141EDAFA8;   // 0x0000000141EDAFA8
extern void* g_0000000141EDAFC8;   // 0x0000000141EDAFC8

// Frees the pending text and clears the context's value, when the handle is set.
static __forceinline void Drop(void*& pHandle)
{
    if (pHandle)
    {
        sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
        g_0000000141EDB0C0 = nullptr;
        unsigned long long nValue = 0;
        sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
        pHandle = nullptr;
    }
}

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

inline IAllocator_415AEB00* GetHeap()
{
    sub_00000001407D0100();
    return &allocator;
}

struct Buffer_140178B50
{
    void* pData;                            // 0x00

    ~Buffer_140178B50()
    {
        IAllocator_415AEB00* pHeap = GetHeap();
        if (pData)
            pHeap->Free(pData);
    }
};
extern Buffer_140178B50* g_0000000141EDAF78;   // 0x0000000141EDAF78
extern Buffer_140178B50* g_0000000141EDAF80;   // 0x0000000141EDAF80

inline void Delete(Buffer_140178B50* pBuffer)
{
    if (pBuffer)
    {
        pBuffer->~Buffer_140178B50();
        GetHeap()->Free(pBuffer);
    }
}

// Frees the window's two buffers and drops the pending text of each of its eight handles.
// 0x0000000140178B50
void sub_0000000140178B50()
{
    Delete(g_0000000141EDAF78);
    Delete(g_0000000141EDAF80);
    g_0000000141EDAF78 = nullptr;
    g_0000000141EDAF80 = nullptr;
    Drop(g_0000000141EDAF98[0]);
    Drop(g_0000000141EDAFA0);
    Drop(g_0000000141EDAFA8);
    Drop(g_0000000141EDAFB0);
    Drop(g_0000000141EDAFC8);
    Drop(g_0000000141EDAFD0);
    Drop(g_0000000141EDAFB8);
    Drop(g_0000000141EDAFC0);
}
