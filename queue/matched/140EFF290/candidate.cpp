// Ported by tools/clone_port.py from the verified 0x00000001410793C0 (sub_00000001410793C0): the same code once relocations are masked.
// 0x00000001410793C0: clears the scratch buffer, resets the count, runs the pair cleanup, frees the scratch buffer again and releases the pair.

typedef void (*Free_0000000140F006C0)(void* pMemory, int nFlags);
extern Free_0000000140F006C0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the fallback of the two-argument free hook at g_141DE7278, so it takes the hook's signature here

struct Buffers_140F006C0
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000140EFF3C0(Buffers_140F006C0* pThis);   // 0x0000000140EFF3C0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140F006C0(Buffers_140F006C0* pThis);   // 0x0000000140F006C0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

inline void FreeMemory_1410793C0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Scratch_1410793C0
{
    void* pData;                            // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C

    void FreeData()
    {
        if (pData)
        {
            FreeMemory_1410793C0(pData);
            pData = nullptr;
        }
    }

    void Clear()
    {
        nCapacity = 0;
        FreeData();
        nSize = 0;
    }
};

struct Owner_1410793C0
{
    Buffers_140F006C0 tBuffers;             // 0x00
    char unk0x10[8];
    int nUsed;                              // 0x18
    char unk0x1C[4];
    Scratch_1410793C0 tScratch;             // 0x20
};

// 0x0000000140EFF290
void sub_0000000140EFF290(Owner_1410793C0* pThis)
{
    pThis->tScratch.Clear();
    pThis->nUsed = 0;
    sub_0000000140EFF3C0(&pThis->tBuffers);
    pThis->tScratch.FreeData();
    sub_0000000140F006C0(&pThis->tBuffers);
}
