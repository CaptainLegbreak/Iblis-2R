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

typedef struct _iobuf FILE;
extern "C" int fclose(FILE* pStream);

extern const char g_000000014178AC18[];   // 0x000000014178AC18

struct File_140BE9D30
{
    const void* pVtbl;                      // 0x00
    FILE* pFile;                            // 0x08
};

// Scalar deleting destructor: closes the file, then frees through the default allocator when bit 0 is set.
// 0x0000000140BE9D30
File_140BE9D30* sub_0000000140BE9D30(File_140BE9D30* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014178AC18;
    if (pThis->pFile)
    {
        fclose(pThis->pFile);
        pThis->pFile = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
